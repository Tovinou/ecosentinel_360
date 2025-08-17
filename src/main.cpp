#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <DHT.h>
#include <ESP32Servo.h>
#include <NimBLEDevice.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>

// Include our custom headers
#include "ecosentinel.h"

// Global objects
WiFiClient espClient;
PubSubClient mqtt(espClient);
AsyncWebServer server(80);
DHT dht(4, DHT22); // DHT22 sensor on GPIO4

// System state
static system_state_t g_system_state = SYSTEM_IDLE;
static sensor_data_t g_sensor_data = {0};
static bool g_system_initialized = false;

// Function declarations
void setupWiFi();
void setupMQTT();
void setupWebServer();
void readSensors();
void processData();
void publishData();

void setup() {
    Serial.begin(115200);
    Serial.println("EcoSentinel 360 Starting...");
    
    // Initialize sensors
    dht.begin();
    
    // Initialize WiFi
    setupWiFi();
    
    // Initialize MQTT
    setupMQTT();
    
    // Initialize web server
    setupWebServer();
    
    g_system_initialized = true;
    Serial.println("EcoSentinel 360 initialized successfully");
}

void loop() {
    if (!g_system_initialized) {
        delay(1000);
        return;
    }
    
    // Read sensor data
    readSensors();
    
    // Process data
    processData();
    
    // Publish data periodically
    static unsigned long lastPublish = 0;
    if (millis() - lastPublish > 30000) { // Every 30 seconds
        publishData();
        lastPublish = millis();
    }
    
    // Handle MQTT
    mqtt.loop();
    
    // Small delay
    delay(100);
}

void setupWiFi() {
    WiFi.begin("EcoSentinel_Network", "password");
    
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    
    Serial.println();
    Serial.println("WiFi connected");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
}

void setupMQTT() {
    mqtt.setServer("localhost", 1883);
    
    if (mqtt.connect("EcoSentinel360")) {
        Serial.println("MQTT connected");
        mqtt.subscribe("ecosentinel/control");
    } else {
        Serial.println("MQTT connection failed");
    }
}

void setupWebServer() {
    server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
        request->send(200, "text/html", "<h1>EcoSentinel 360</h1><p>System is running</p>");
    });
    
    server.on("/status", HTTP_GET, [](AsyncWebServerRequest *request) {
        StaticJsonDocument<200> doc;
        doc["status"] = "running";
        doc["uptime"] = millis() / 1000;
        doc["free_heap"] = ESP.getFreeHeap();
        
        String response;
        serializeJson(doc, response);
        request->send(200, "application/json", response);
    });
    
    server.begin();
    Serial.println("Web server started");
}

void readSensors() {
    // Read DHT sensor
    g_sensor_data.temperature = dht.readTemperature();
    g_sensor_data.humidity = dht.readHumidity();
    
    // Read other sensors (implement as needed)
    g_sensor_data.motion_level = 0; // Placeholder
    g_sensor_data.sound_level = 0;  // Placeholder
    g_sensor_data.light_level = 0;  // Placeholder
    
    // Update timestamp
    g_sensor_data.timestamp = millis();
}

void processData() {
    // Process sensor data
    if (g_sensor_data.temperature > 30.0) {
        g_system_state = SYSTEM_ALERT;
        Serial.println("High temperature alert!");
    } else if (g_sensor_data.motion_level > 0) {
        g_system_state = SYSTEM_ACTIVE;
    } else {
        g_system_state = SYSTEM_IDLE;
    }
}

void publishData() {
    if (!mqtt.connected()) {
        return;
    }
    
    StaticJsonDocument<200> doc;
    doc["temperature"] = g_sensor_data.temperature;
    doc["humidity"] = g_sensor_data.humidity;
    doc["motion"] = g_sensor_data.motion_level;
    doc["sound"] = g_sensor_data.sound_level;
    doc["light"] = g_sensor_data.light_level;
    doc["timestamp"] = g_sensor_data.timestamp;
    doc["state"] = g_system_state;
    
    String jsonString;
    serializeJson(doc, jsonString);
    
    mqtt.publish("ecosentinel/sensors", jsonString.c_str());
    Serial.println("Data published: " + jsonString);
}
