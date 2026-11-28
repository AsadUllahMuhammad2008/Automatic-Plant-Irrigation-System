// Sensor: capacitive SEN0193 analog output on A0.
// Relay: active-high input on D7 (project setting: activeLow=false).

// Pins used to connect the sensor and relay to the Arduino.
const uint8_t RELAY_PIN = 7;
const uint8_t SOIL_PIN = A0;

// The sensor reading gets smaller as the soil gets wetter. These starting
// thresholds are based on about 520 in dry air and 260 in water. Adjust them
// after checking readings from your own sensor and soil.
const int PUMP_ON_DRY_THRESHOLD = 430;  // Start watering at or above this value.
const int PUMP_OFF_WET_THRESHOLD = 360; // Stop watering at or below this value.

// Average several readings to reduce noise. Check soil once per second and
// print a regular status message every five seconds.
const uint8_t SAMPLE_COUNT = 8;
const unsigned long SAMPLE_INTERVAL_MS = 1000;
const unsigned long REPORT_INTERVAL_MS = 5000;

// Remember the commanded pump state so the two thresholds can provide
// hysteresis (a gap that helps prevent rapid relay switching).
bool pumpOn = false;
unsigned long lastSampleMs = 0;
unsigned long lastReportMs = 0;

// Take several quick ADC readings and return their average (0 to 1023 on Uno).
int readMoistureAverage()
{
  unsigned long total = 0;
  for (uint8_t i = 0; i < SAMPLE_COUNT; ++i)
  {
    total += analogRead(SOIL_PIN);
    delay(5);
  }
  return total / SAMPLE_COUNT;
}

// Set the relay output and update the state used by the control logic.
void setPump(bool on)
{
  pumpOn = on;
  // activeLow=false: HIGH energizes the relay; LOW leaves it off.
  digitalWrite(RELAY_PIN, on ? HIGH : LOW);
}

void setup()
{
  Serial.begin(9600); // Enable status messages in the Serial Monitor.

  // Initialize the relay OFF before configuring its pin as an output.
  digitalWrite(RELAY_PIN, LOW);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(SOIL_PIN, INPUT);

  Serial.println(F("Soil moisture pump controller ready; pump OFF."));
}

void loop()
{
  // Use millis() to wait between checks without pausing the whole program.
  const unsigned long now = millis();
  if (now - lastSampleMs < SAMPLE_INTERVAL_MS) return;
  lastSampleMs = now;

  const int moisture = readMoistureAverage();

  // Values very close to either ADC rail may indicate a disconnected or
  // shorted sensor. In that case, stop the pump rather than keep watering.
  if (moisture <= 5 || moisture >= 1018)
  {
    setPump(false);
    Serial.print(F("Sensor reading out of range: "));
    Serial.print(moisture);
    Serial.println(F("; pump OFF."));
    lastReportMs = now;
    return; // Skip normal moisture control for this faulty reading.
  }

  // Start only when currently OFF and the reading indicates dry soil.
  // Stop only when currently ON and the reading indicates sufficiently wet soil.
  // The different thresholds create hysteresis and reduce relay chatter.
  if (!pumpOn && moisture >= PUMP_ON_DRY_THRESHOLD)
  {
    setPump(true);
    Serial.println(F("Soil dry; pump ON."));
  }
  else if (pumpOn && moisture <= PUMP_OFF_WET_THRESHOLD)
  {
    setPump(false);
    Serial.println(F("Soil wet enough; pump OFF."));
  }

  // Periodically report the filtered sensor value and current pump state.
  if (now - lastReportMs >= REPORT_INTERVAL_MS)
  {
    Serial.print(F("Moisture ADC: "));
    Serial.print(moisture);
    Serial.print(F(" | pump: "));
    Serial.println(pumpOn ? F("ON") : F("OFF"));
    lastReportMs = now;
  }
}

