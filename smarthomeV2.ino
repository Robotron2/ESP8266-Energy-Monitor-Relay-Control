#include <ESP8266WiFi.h>
#include <ESPAsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <Wire.h>
#include <Ticker.h>
#include <FS.h>
#include <ArduinoJson.h>
#include "EmonLib.h"
#include <EEPROM.h>


// Define WiFi credentials
const char* ssid = "name-for-wifi-name";
const char* password = "wifi-password";

// Relay Pins
#define relay1Pin 5  // D1 corresponds to GPIO5
#define relay2Pin 4  // D2 corresponds to GPIO4
#define relay3Pin 0  // D3 corresponds to GPIO0

// Manual override buttons
#define button1Pin 2  // D4 corresponds to GPIO2
#define button2Pin 14 // D5 corresponds to GPIO14
#define button3Pin 12 // D6 corresponds to GPIO12

// Variables to store current relay states
bool relay1State = false;
bool relay2State = false;
bool relay3State = false;

// Energy consumption tracking
double voltage = 0.0;
double current = 0.0;
double power = 0.0;
double accumulatedEnergy = 0.0;


// Variables for energy tracking
#define resetPin 2   
#define defaultKWh -1.0
#define defaultResetTime 0xFFFFFFFF

unsigned long lastSaveTime = 0;
const unsigned long saveInterval = 300000;  
unsigned long lastResetTime = 0;
const unsigned long resetInterval = 604800000;  // 1 week



EnergyMonitor emon1;  

Ticker dataTicker;
Ticker syncTicker;  // For periodic synchronization
Ticker saveDataTicker;  // Saving data periodically
Ticker resetTicker;  // For weekly energy reset


// Debounce timing for buttons
unsigned long lastDebounceTime1 = 0;
unsigned long lastDebounceTime2 = 0;
unsigned long lastDebounceTime3 = 0;
unsigned long debounceDelay = 300;  // milliseconds

// Function prototypes
void requestData();
void sendPowerData();
void updateRelayStates();
void checkManualRelayOverride();
void initWebSocket();
void webSocketEvent(AsyncWebSocket* server, AsyncWebSocketClient* client, AwsEventType type, void* arg, uint8_t* data, size_t len);

AsyncWebServer server(80);
AsyncWebSocket ws("/ws");

void setup() {
  Serial.begin(115200);

  if (!SPIFFS.begin()) {
    Serial.println("Failed to mount file system");
    return;
  }

  // Initialize WiFi in hotspot mode
  WiFi.softAP(ssid, password);
  IPAddress myIP = WiFi.softAPIP();
  Serial.print("Hotspot IP: ");
  Serial.println(myIP);

  // Initialize relays and buttons
  pinMode(relay1Pin, OUTPUT);
  pinMode(relay2Pin, OUTPUT);
  pinMode(relay3Pin, OUTPUT);

  pinMode(button1Pin, INPUT_PULLUP);
  pinMode(button2Pin, INPUT_PULLUP);
  pinMode(button3Pin, INPUT_PULLUP);

  // Emon current sensor calibration
  emon1.current(A0, 7);

    //Begin EEPROM
  EEPROM.begin(512);
  
  // Read stored kWh from EEPROM and check validity
  accumulatedEnergy = readEnergyFromEEPROM();
  if (accumulatedEnergy == defaultKWh) {
    Serial.println("EEPROM uninitialized or corrupted, resetting kWh to 0.");
    accumulatedEnergy = 0.0;
    saveEnergyToEEPROM();
  }
  lastResetTime = readResetTimeFromEEPROM();
  if (lastResetTime == defaultResetTime) {
    Serial.println("EEPROM uninitialized or corrupted, setting default reset time.");
    lastResetTime = millis();
    saveResetTimeToEEPROM(lastResetTime);
  }

  Serial.println("Restored kWh value: " + String(accumulatedEnergy));
  Serial.println("Last reset timestamp: " + String(lastResetTime));
  
  Serial.println("Waiting for arduino...");
  delay(3000); //Delay to ensure Arduino is fully on before requesting for data.

  

  // Start I2C for Arduino communication
  Wire.begin();

  // Set up WebSocket server
  initWebSocket();

  // Set up Web server to serve the web dashboard
  server.on("/", HTTP_GET, [](AsyncWebServerRequest* request) {
    request->send(SPIFFS, "/dashboard.html", String(), false);
  });

  server.on("/styles.css", HTTP_GET, [](AsyncWebServerRequest* request) {
    request->send(SPIFFS, "/styles.css", "text/css");
  });

  server.on("/highcharts.js", HTTP_GET, [](AsyncWebServerRequest* request) {
    request->send(SPIFFS, "/highcharts.js", "text/javascript");
  });

  // Serve static files
  server.serveStatic("/", SPIFFS, "/");

  // Start the server
  server.begin();

  // Set up Ticker to request data every second
  dataTicker.attach(1, requestData);

  // Set up periodic synchronization of relay states every 3 seconds
  syncTicker.attach(3, sendPowerData);


}

void loop() {
  // WebSocket handler
  ws.cleanupClients();

  // Manual button overrides
  checkManualRelayOverride();
    // Autosave energy data
  if (millis() - lastSaveTime >= saveInterval) {
    autoSaveEnergyToEEPROM();
    lastSaveTime = millis();
  }

  // Auto-reset energy data after a week
  if (millis() - lastResetTime >= resetInterval) {
    resetEnergyData();
    Serial.println("Automatic reset triggered. kWh value reset.");
  }
}

// Calculate current using EmonLib
float calculateCurrent() {
    double Irms = emon1.calcIrms(1480);
    if(Irms < 0.05){
        return 0.00;
    }
    return Irms;
}

//Request through I2C
void requestData() {
  Wire.requestFrom(8, 4);  // Request data from Arduino

  if (Wire.available() == 4) {
    int receivedVoltage = Wire.read();  // Read voltage
    relay1State = Wire.read();          // Read relay 1 state
    relay2State = Wire.read();          // Read relay 2 state
    relay3State = Wire.read();          // Read relay 3 state

    // Ensure relay states are correctly interpreted as true/false
    relay1State = (relay1State == LOW);
    relay2State = (relay2State == LOW);
    relay3State = (relay3State == LOW);

    Serial.print("Relay 1 State: ");
    Serial.println(relay1State);
    Serial.print("Relay 2 State: ");
    Serial.println(relay2State);
    Serial.print("Relay 3 State: ");
    Serial.println(relay3State);

    // Check for invalid readings (e.g., negative values or out-of-range values)   
      if (receivedVoltage >= 0 ) {
      voltage = receivedVoltage * 4;  // Scale the received value if needed
      Serial.print("Voltage: ");
      Serial.println(voltage);
      
      current = calculateCurrent();
      Serial.print("Current: ");
      Serial.println(current);

      power = voltage * current;
      
      static unsigned long lastMeasurementTime = millis();

    unsigned long currentTime = millis();
    double deltaHours = (currentTime - lastMeasurementTime) / 3600000.0;

    accumulatedEnergy += (power / 1000.0) * deltaHours; // Energy in kWh

    lastMeasurementTime = currentTime;

    sendPowerData();  // Send updated power data to WebSocket clients
    
} else {
      Serial.println("Error: Invalid data received from Arduino");
    }
  } else {
    Serial.println("Error: No or incomplete data received from Arduino");
  }
}

void sendPowerData() {
  DynamicJsonDocument json(1024);
  json["voltage"] = voltage;
  json["current"] = current;
  json["power"] = power;
  json["energy"] = accumulatedEnergy;
  json["relay1"] = relay1State;
  json["relay2"] = relay2State;
  json["relay3"] = relay3State;

  String jsonString;
  serializeJson(json, jsonString);
  ws.textAll(jsonString);  // Broadcast JSON data to all WebSocket clients
}

// Manual button handler for relay overrides with debounce logic
//Sending button press commands to Arduino via I2C
void sendRelayCommandToArduino(uint8_t relayNumber) {
  Wire.beginTransmission(8);  // Start communication with Arduino (address 8)
  Wire.write(relayNumber);    // Send the relay number (1, 2, or 3)
  Wire.endTransmission();     // End communication
}

// Modify manual relay override to send I2C commands to Arduino
void checkManualRelayOverride() {
  unsigned long currentTime = millis();

  // Handle relay 1
  if (digitalRead(button1Pin) == LOW && (currentTime - lastDebounceTime1 > debounceDelay)) {
    lastDebounceTime1 = currentTime;
    sendRelayCommandToArduino(1);  // Send command to toggle relay 1
    delay(100);  // Allow time for Arduino to process
    requestData();  // Sync after toggle
  }

  // Handle relay 2
  if (digitalRead(button2Pin) == LOW && (currentTime - lastDebounceTime2 > debounceDelay)) {
    lastDebounceTime2 = currentTime;
    sendRelayCommandToArduino(2);  // Send command to toggle relay 2
    delay(100);
    requestData();  // Sync after toggle
  }

  // Handle relay 3
  if (digitalRead(button3Pin) == LOW && (currentTime - lastDebounceTime3 > debounceDelay)) {
    lastDebounceTime3 = currentTime;
    sendRelayCommandToArduino(3);  // Send command to toggle relay 3
    delay(100);
    requestData();  // Sync after toggle
  }
}

// Update relay states after manual button control
void updateRelayStates() {
  sendPowerData();  // Send updated relay states to WebSocket clients
}

/***************************************** EEPROM Manipulation start ********************************************************************/ 

void saveEnergyToEEPROM() {
  EEPROM.put(0, accumulatedEnergy);
  EEPROM.commit();
  Serial.println("kWh value saved: " + String(accumulatedEnergy));
  delay(100);

}

void autoSaveEnergyToEEPROM() {
  saveEnergyToEEPROM();
  Serial.println("kWh value autosaved: " + String(accumulatedEnergy));
}

// Save the last reset time to EEPROM (after the energy value, at address 4)
void saveResetTimeToEEPROM(unsigned long resetTime) {
  EEPROM.put(4, resetTime);
  EEPROM.commit();
  delay(100);
}

float readEnergyFromEEPROM() {
  float value;
  EEPROM.get(0, value);
  Serial.println(value);
  if (isnan(value) || value < 0.0) {  
    return defaultKWh;
  }
  return value;
}

// Read the last reset time from EEPROM
unsigned long readResetTimeFromEEPROM() {
  unsigned long resetTime;
  EEPROM.get(4, resetTime);
  if (resetTime == 0xFFFFFFFF || resetTime == 0) {  // Check if data is uninitialized
    return defaultResetTime;  // Return a default error value
  }
  return resetTime;
}

// Reset energy data
void resetEnergyData() {
  accumulatedEnergy = 0.0;
  lastResetTime = millis();
  saveEnergyToEEPROM();
  saveResetTimeToEEPROM(lastResetTime);
  Serial.println("Energy data reset.");
  sendPowerData();  // Send updated data to WebSocket clients
}

/***************************************** EEPROM Manipulation End ********************************************************************/




// Initialize WebSocket server
void initWebSocket() {
  ws.onEvent(webSocketEvent);
  server.addHandler(&ws);
}

// WebSocket event handler
void webSocketEvent(AsyncWebSocket* server, AsyncWebSocketClient* client, AwsEventType type, void* arg, uint8_t* data, size_t len) {
  if (type == WS_EVT_CONNECT) {
    Serial.printf("WebSocket client #%u connected\n", client->id());
    sendPowerData();  // Send initial data with relay states immediately upon connection
  } else if (type == WS_EVT_DATA) {
    AwsFrameInfo* info = (AwsFrameInfo*)arg;
    if (info->final && info->index == 0 && info->len == len && info->opcode == WS_TEXT) {
      data[len] = 0;  // Null-terminate the message
      DynamicJsonDocument json(1024);
      deserializeJson(json, (char*)data);

      if (json.containsKey("action")) {
        String action = json["action"];

        if (action == "toggleRelay") {
          String relay = json["relay"];
          if (relay == "relay1") {
            sendRelayCommandToArduino(1);
          } else if (relay == "relay2") {
            sendRelayCommandToArduino(2);
          } else if (relay == "relay3") {
            sendRelayCommandToArduino(3);
          }
          delay(100);  // Allow time for the Arduino to update the relay state
          requestData();  // Sync after toggle
        }else if(action == "reset"){
            resetEnergyData();
        }
      }
    }
  }
}