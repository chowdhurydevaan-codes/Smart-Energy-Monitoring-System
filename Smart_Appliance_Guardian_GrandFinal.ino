
#define BLYNK_TEMPLATE_ID "TMPL3qfoAOzGI"
#define BLYNK_TEMPLATE_NAME "Smart Appliannce Guardian"
#define BLYNK_AUTH_TOKEN "Z2yuW4piVGlAZW3vCDbaTYHWFrkYfJP2"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <PZEM004Tv30.h>

char ssid[] = "ILM_4G";
char pass[] = "Ilm@16664";

PZEM004Tv30 pzem(Serial2, 16, 17);

BlynkTimer timer;

const float WARNING_VOLTAGE = 250.0;
const float CRITICAL_VOLTAGE = 260.0;

String currentStatus = "STARTING";
String previousStatus = "STARTING";

void readAndSendData() {

  float voltage = pzem.voltage();
  float current = pzem.current();
  float power = pzem.power();
  float energy = pzem.energy();
  float frequency = pzem.frequency();
  float pf = pzem.pf();

  // Determine whether voltage is a valid, non-zero reading.
  bool voltageValid = !isnan(voltage) && voltage > 1.0;

  float displayVoltage = 0.0;
  float displayCurrent = 0.0;
  float displayPower = 0.0;
  float displayFrequency = 0.0;
  float displayPF = 0.0;

  if (voltageValid) {

    displayVoltage = voltage;

    if (!isnan(current)) displayCurrent = current;
    if (!isnan(power)) displayPower = power;
    if (!isnan(frequency)) displayFrequency = frequency;
    if (!isnan(pf)) displayPF = pf;

  } else {
    // These are inferred display values, NOT actual measurements.
    displayVoltage = 0.0;
    displayCurrent = 0.0;
    displayPower = 0.0;
    displayFrequency = 0.0;
    displayPF = 0.0;
  }

  bool allValid =
    voltageValid &&
    !isnan(current) &&
    !isnan(power) &&
    !isnan(energy) &&
    !isnan(frequency) &&
    !isnan(pf);

  if (!voltageValid) {
    currentStatus = "APPLIANCE OFF / VOLTAGE INVALID";
  }
  else if (!allValid) {
    currentStatus = "CHECK SENSOR";
  }
  else if (voltage >= CRITICAL_VOLTAGE) {
    currentStatus = "CRITICAL";
  }
  else if (voltage >= WARNING_VOLTAGE) {
    currentStatus = "WARNING";
  }
  else {
    currentStatus = "NORMAL";
  }

  Serial.println();
  Serial.println("SMART APPLIANCE GUARDIAN");
  Serial.println("----------------------------");

  Serial.print("Voltage: ");
  Serial.print(displayVoltage, 2);
  Serial.println(" V");

  Serial.print("Current: ");
  Serial.print(displayCurrent, 4);
  Serial.println(" A");

  Serial.print("Power: ");
  Serial.print(displayPower, 2);
  Serial.println(" W");

  Serial.print("Energy: ");
  if (isnan(energy)) {
    Serial.println("INVALID");
  } else {
    Serial.print(energy, 4);
    Serial.println(" kWh");
  }

  Serial.print("Frequency: ");
  Serial.print(displayFrequency, 2);
  Serial.println(" Hz");

  Serial.print("Power Factor: ");
  Serial.println(displayPF, 4);

  Serial.print("System Status: ");
  Serial.println(currentStatus);

  Serial.println("Protection: MONITORING ONLY");

  if (!voltageValid) {
    Serial.println("DISPLAY NOTE: 0 VALUES ARE INFERRED, NOT ACTUAL MEASUREMENTS");
  }
  else if (!allValid) {
    Serial.println("Sensor Status: PARTIAL SENSOR ERROR");
  }
  else {
    Serial.println("Sensor Status: SENSOR VALID");
  }

  Serial.println("----------------------------");

  if (Blynk.connected()) {

    Blynk.virtualWrite(V0, displayVoltage);
    Blynk.virtualWrite(V1, displayCurrent);
    Blynk.virtualWrite(V2, displayPower);

    if (!isnan(energy)) {
      Blynk.virtualWrite(V3, energy);
    }

    Blynk.virtualWrite(V4, displayFrequency);
    Blynk.virtualWrite(V5, displayPF);
    Blynk.virtualWrite(V6, currentStatus);
    Blynk.virtualWrite(V7, "MONITORING ONLY");

    if (!voltageValid) {
      Blynk.virtualWrite(V8, "INFERRED OFF - NOT ACTUAL MEASUREMENTS");
    }
    else if (!allValid) {
      Blynk.virtualWrite(V8, "PARTIAL SENSOR ERROR");
    }
    else {
      Blynk.virtualWrite(V8, "SENSOR VALID");
    }
  }

  if (currentStatus != previousStatus) {
    Serial.print("STATUS CHANGED: ");
    Serial.print(previousStatus);
    Serial.print(" -> ");
    Serial.println(currentStatus);

    previousStatus = currentStatus;
  }
}

void setup() {

  Serial.begin(115200);

  Serial.println();
  Serial.println("SMART APPLIANCE GUARDIAN");
  Serial.println("Starting system...");
  Serial.println("----------------------------");

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  Serial.println("Blynk connection established.");

  timer.setInterval(3000L, readAndSendData);
}

void loop() {
  Blynk.run();
  timer.run();
}
