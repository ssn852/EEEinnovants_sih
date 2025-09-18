#define BLYNK_TEMPLATE_ID "TMPL3-QyBTa2_"
#define BLYNK_TEMPLATE_NAME "Solar Panel"
#define BLYNK_AUTH_TOKEN "EFjmpShdsgyTrhPQ613PkdUJsAtkjIer"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

// Your WiFi credentials
char ssid[] = "Excitel_Nadiger 2.4G";
char pass[] = "nadiger@garp";

// Blynk Auth Token
char auth[] = BLYNK_AUTH_TOKEN;

// Pin setup
#define VOLTAGE_PIN 34   // ADC1_CH6
#define CURRENT_PIN 35   // ADC1_CH7
#define TEMP_PIN    36   // ADC1_CH0
#define RELAY_SOLAR 25
#define RELAY_LOAD  26

// Calibration constants
float vRef = 3.3;      // ESP32 ADC reference voltage
int adcMax = 4095;     // 12-bit ADC

// Current sensor sensitivity (example for ACS712-5A)
float sensitivity = 0.185; // V/A (change for 20A = 0.100, 30A = 0.066)

// Relay control from Blynk
BLYNK_WRITE(V3) {  // Solar relay
  int state = param.asInt();
  digitalWrite(RELAY_SOLAR, state ? LOW : HIGH); // LOW = ON for active low relay
}

BLYNK_WRITE(V4) {  // Load relay
  int state = param.asInt();
  digitalWrite(RELAY_LOAD, state ? LOW : HIGH);
}

void setup() {
  Serial.begin(115200);

  // Relay pins
  pinMode(RELAY_SOLAR, OUTPUT);
  pinMode(RELAY_LOAD, OUTPUT);
  digitalWrite(RELAY_SOLAR, HIGH); // start OFF
  digitalWrite(RELAY_LOAD, HIGH);

  // Connect to Blynk
  Blynk.begin(auth, ssid, pass);
}

void loop() {
  Blynk.run();

  // --- Voltage Measurement ---
  int rawVolt = analogRead(VOLTAGE_PIN);
  float voltage = (rawVolt * vRef) / adcMax;  // raw ADC voltage
  // Adjust with voltage divider if used (example: R1=30k, R2=7.5k => factor = 5)
  float solarVoltage = voltage * 5.0;

  // --- Current Measurement ---
  int rawCurrent = analogRead(CURRENT_PIN);
  float sensorVolt = (rawCurrent * vRef) / adcMax;
  float current = (sensorVolt - (vRef / 2)) / sensitivity; 

  // --- Temperature Measurement ---
  int rawTemp = analogRead(TEMP_PIN);
  float tempVolt = (rawTemp * vRef) / adcMax;
  float temperature = tempVolt * 100;  // LM35 = 10mV/°C

  // --- Round to 2 decimals ---
  solarVoltage = round(solarVoltage * 100) / 100.0;
  current = round(current * 100) / 100.0;
  temperature = round(temperature * 100) / 100.0;

  // --- Send to Blynk ---
  Blynk.virtualWrite(V0, solarVoltage);
  Blynk.virtualWrite(V1, current);
  Blynk.virtualWrite(V2, temperature);

  // --- Debug Serial ---
  Serial.print("Voltage: "); Serial.print(solarVoltage); Serial.print(" V, ");
  Serial.print("Current: "); Serial.print(current); Serial.print(" A, ");
  Serial.print("Temp: "); Serial.print(temperature); Serial.println(" °C");

  delay(2000); // Update every 2 seconds
}