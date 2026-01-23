#include <WiFi.h> 
#include <PubSubClient.h>
#include "fms.h"

// ----------------- WiFi -----------------
const char* ssid = "iPhone";
const char* password = "francis_2002";

// ----------------- MQTT -----------------
const char* mqttServer = "172.20.10.2";
const int mqttPort = 1883;

// ----------------- Clientes -----------------
WiFiClient espClient;
PubSubClient client(espClient);

// ----------------- Prototipo -----------------
void wifiTask(void *pvParameters);

// ----------------- Variables gyro -----------------
float gyroX = 0.0;
float gyroY = 0.0;

// ----------------- Callback MQTT -----------------
void callback(char* topic, byte* payload, unsigned int length) {

    char msg[length + 1];
    memcpy(msg, payload, length);
    msg[length] = '\0';

  /*  Serial.println("\n----- MQTT -----");
    Serial.print("Topic: ");
    Serial.println(topic);
    Serial.print("Mensaje: ");
    Serial.println(msg);
    Serial.println("----------------");*/

    // ---------- Gyro ----------
    if (strcmp(topic, "esp32/gyroX") == 0) {
        gyroY = atof(msg);
       // Serial.print("Gyro Y: ");
     //Serial.print(gyroX);
       // Serial.print(" ");
        return;
    }

    if (strcmp(topic, "esp32/gyroY") == 0) {
        gyroX = atof(msg);
        //Serial.print("Gyro X: ");
        //Serial.print(gyroY);
        //Serial.println("");
        return;
    }

    // ---------- Control FMS ----------
    if (strcmp(msg, "Manual") == 0) {
        fmsFlagsState.isManual = true;
        fmsFlagsState.isLine = false;
        fmsFlagsState.isGyro = false;
    }
    else if (strcmp(msg, "Line") == 0) {
        fmsFlagsState.isManual = false;
        fmsFlagsState.isLine = true;
        fmsFlagsState.isGyro = false;
    }
    else if (strcmp(msg, "gyro") == 0) {
        fmsFlagsState.isManual = false;
        fmsFlagsState.isLine = false;
        fmsFlagsState.isGyro = true;
    }
        
    else if (strcmp(msg, "up") == 0)  dir = 0;
    else if (strcmp(msg, "down") == 0)  dir = 1;
    else if (strcmp(msg, "der") == 0)  dir = 2;
    else if (strcmp(msg, "iz") == 0)   dir = 3;
    else if (strcmp(msg, "stop") == 0) dir = 4;
}

// ----------------- Reconexión MQTT -----------------
void reconnectMQTT() {
    while (!client.connected()) {
        Serial.print("Conectando a MQTT...");
        if (client.connect(WiFi.macAddress().c_str())) {
            Serial.println(" OK");
            client.subscribe("esp32/fmsCoche");
            client.subscribe("esp32/gyroX");
            client.subscribe("esp32/gyroY");
        } else {
            Serial.print(" ERROR rc=");
            Serial.print(client.state());
            Serial.println(" -> reintentando");
            vTaskDelay(pdMS_TO_TICKS(2000));
        }
    }
}

// ----------------- Tarea WiFi/MQTT -----------------
void wifiTask(void *pvParameters) {

    FMSFlagsState *fmsFlags = (FMSFlagsState *)pvParameters;//Hacemos un casteo del parámetro de entrada

    Serial.print("Conectando a WiFi");
    WiFi.begin(ssid, password);

    while (WiFi.status() != WL_CONNECTED) {
        Serial.print(".");
        vTaskDelay(pdMS_TO_TICKS(500));
    }

    Serial.println("\nWiFi conectado");
    Serial.print("IP ESP32: ");
    Serial.println(WiFi.localIP());

    fmsFlags->isConecting = true;

    client.setServer(mqttServer, mqttPort);
    client.setCallback(callback);

    for (;;) {
        if (!client.connected()) {//Si no estamos conectados a MQTT, se volvera  a reconectar
            reconnectMQTT();
        }
        client.loop();
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}
