#include <OneWire.h>
#include <DallasTemperature.h>
#include <PinChangeInterrupt.h>  // Library for pin change interrupts

// --- Definition of temperature sensors (DS18B20) ---
#define ONE_WIRE_BUS 7  // Pin used for DS18B20
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

// Unique addresses of the sensors (to identify if multiple probes)
DeviceAddress probes[4];  // Array to store addresses of probes
int numberOfProbes = 0;   // Number of detected probes

// --- Configuration of flow meters ---
const int flowMeterPins[] = {2, 3, 4, 5};  // Pins connected to flow meters
volatile int pulseCounts[4] = {0, 0, 0, 0};  // Pulse counters for each flow meter
float flowRates[4];  // Flow rates in liters per minute (L/min)
const float CALIBRATION_FACTOR = 7.5;  // Calibration factor of the flow meter

// Variables to manage time
unsigned long previousTime = 0;

void setup() {
  Serial.begin(9600);

  // --- Initialization of temperature sensors ---
  sensors.begin();
  numberOfProbes = sensors.getDeviceCount();  // Count connected probes

  if (numberOfProbes > 4) numberOfProbes = 4;  // Limit to 4 probes
  for (int i = 0; i < numberOfProbes; i++) {
    if (!sensors.getAddress(probes[i], i)) {
      Serial.print("Error: Unable to read address of probe ");
      Serial.println(i);
    }
  }

  // --- Configuration of flow meters ---
  for (int i = 0; i < 4; i++) {
    pinMode(flowMeterPins[i], INPUT_PULLUP);  // Set pins as input with pull-up
    attachPCINT(digitalPinToPCINT(flowMeterPins[i]), flowMeterCounter0 + i, CHANGE);  // Attach interrupts
  }
}

void loop() {
  unsigned long currentTime = millis();

  // Calculate every 1 second
  if (currentTime - previousTime >= 1000) {
    // Disable interrupts for calculations
    for (int i = 0; i < 4; i++) {
      detachPCINT(digitalPinToPCINT(flowMeterPins[i]));
    }

    // --- Read temperatures ---
    Serial.print("Temperatures (°C): ");
    for (int i = 0; i < 4; i++) {
      if (i < numberOfProbes) {
        float temp = sensors.getTempC(probes[i]);
        if (temp == -127.00) {  // If the value is -127°C, it's a read error
          Serial.print("Error ");
        } else {
          Serial.print(temp, 2);
          Serial.print(" ");
        }
      } else {
        Serial.print("NC ");  // Indicates "Not Connected"
      }
    }
    Serial.println();

    // --- Calculate flow rates ---
    Serial.print("Flow Rates (L/min): ");
    for (int i = 0; i < 4; i++) {
      flowRates[i] = pulseCounts[i] / CALIBRATION_FACTOR;  // Calculate flow rate
      Serial.print(flowRates[i], 2);  // Display with 2 decimals
      Serial.print(" ");
      pulseCounts[i] = 0;  // Reset counter
    }
    Serial.println();

    // Reactivate interrupts
    for (int i = 0; i < 4; i++) {
      attachPCINT(digitalPinToPCINT(flowMeterPins[i]), flowMeterCounter0 + i, CHANGE);
    }

    previousTime = currentTime;  // Update previous time
  }
}

// --- Interrupt function for each flow meter ---
void flowMeterCounter0() {
  pulseCounts[0]++;
}

void flowMeterCounter1() {
  pulseCounts[1]++;
}

void flowMeterCounter2() {
  pulseCounts[2]++;
}

void flowMeterCounter3() {
  pulseCounts[3]++;
}
