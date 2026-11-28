# Automatic Plant Irrigation System
An Arduino-based automatic watering system that monitors soil moisture and switches a water pump through a relay. The controller reads a capacitive soil-moisture sensor, averages multiple readings to reduce noise, and uses two moisture thresholds to avoid rapid relay switching.


## Project overview
The system is designed to:
1. Read an analog value from a capacitive soil-moisture sensor.
2. Average readings to reduce short-term measurement noise.
3. Start the pump when the reading indicates that the soil is dry.
4. Keep the pump running until the reading indicates that the soil is sufficiently wet.
5. Turn the pump off if the sensor reading is close to either ADC limit, as a basic disconnected/shorted-sensor safeguard.
6. Print pump events and periodic readings to the Arduino Serial Monitor.
Circuit diagram

The supplied diagram illustrates an Arduino Uno, capacitive soil-moisture sensor, relay module, separate pump supply, and water pump. Use the wiring table below as the code-level connection reference, and check the exact labels on your particular relay and sensor modules before powering the circuit.
Main components
Component	Purpose
Arduino Uno (or compatible 5 V board with a 10-bit ADC)	Reads the sensor and controls the relay
Capacitive soil-moisture sensor (for example, SEN0193)	Produces an analog signal related to soil moisture
Single-channel relay module	Switches the pump's separate power circuit
DC water pump	Delivers water to the plant
Suitable pump power supply	Provides the voltage and current required by the pump
Breadboard and jumper wires	Used for low-voltage control connections
Controller power supply	Powers the Arduino, if not powered over USB


The exact pump model and its rated voltage/current are not specified in the supplied code. Select the pump supply and relay contacts to match the pump manufacturer's ratings.
Pin configuration
Arduino pin	Connected to	Description
A0	Sensor analog output (AOUT/`SIG`)	Reads the moisture signal
D7	Relay control input (IN)	Commands the pump relay
5V	Sensor/module logic supply, where supported	Supplies the low-voltage sensor/control side
GND	Sensor ground and relay control-side ground	Common reference for the Arduino control signals


Relay logic: The sketch assumes an active-high relay input: HIGH energizes the relay and LOW de-energizes it. This matches the stated project setting activeLow=false. Some relay modules are active-low. Verify your board's behaviour before connecting the pump; change the output logic if your module is active-low.
Pump-side wiring concept
Use the relay's isolated contact terminals (typically COM, NO, and NC) to switch the pump supply. For a pump that should be off by default, the usual arrangement is:
- Pump supply positive → relay COM.
- Relay NO → pump positive.
- Pump negative → pump supply negative.
This is a general wiring concept, not a substitute for checking your module's terminal markings and the pump's specifications. The Arduino must connect to the relay module's control-side supply and ground as required by that module. Do not route pump current through an Arduino I/O pin or the Arduino 5 V pin.
How the controller works
The sensor reading is expected to decrease as the soil gets wetter. The sketch uses the following initial thresholds:
Setting	Default	Meaning
PUMP_ON_DRY_THRESHOLD	430	Start the pump when the averaged ADC value is at or above this value
PUMP_OFF_WET_THRESHOLD	360	Stop the pump when the averaged ADC value is at or below this value
SAMPLE_COUNT	8	Number of readings included in each average
SAMPLE_INTERVAL_MS	1000	Time between moisture checks
REPORT_INTERVAL_MS	5000	Interval for periodic Serial Monitor status output


The thresholds are starting values only. The code comments refer to approximate example readings of 520 in dry air and 260 in water. Those are not guaranteed calibration values for every sensor, soil type, supply voltage, or installation.
Hysteresis (two-threshold control)
The controller uses two different thresholds rather than switching at one boundary:
- When the pump is OFF, it turns ON at a reading of 430 or higher.
- When the pump is ON, it turns OFF at a reading of 360 or lower.
- Between 361 and 429, it retains its previous state.
This gap is called hysteresis. It helps prevent the relay from repeatedly switching when the sensor value fluctuates near a single threshold.
Sensor fault handling
If the averaged reading is 5 or lower, or 1018 or higher, the sketch treats it as an out-of-range reading, turns the pump off, prints a warning, and skips normal moisture control for that sample. This is a simple safeguard; it cannot detect every possible sensor, wiring, or hardware fault.
Software setup
1. Install the Arduino IDE.
2. Connect an Arduino Uno or compatible board to your computer.
3. Open src/irrigation_controller.ino.
4. Select the correct board and serial port in the Arduino IDE.
5. Upload the sketch.
6. Open Tools → Serial Monitor and set the baud rate to 9600.
7. Confirm that the reported moisture values respond plausibly when the sensor is placed in dry and moist soil.
8. Calibrate the thresholds before connecting or operating the pump.
The sketch uses the Arduino core functions and does not require an additional library.
Calibrating the sensor and thresholds
Do not assume that 430 and 360 are correct for your sensor. Calibrate with the sensor installed in the soil and at the depth where it will be used.
1. Upload the sketch and observe Moisture ADC in the Serial Monitor.
2. Record several readings with the soil at the driest condition at which watering should begin.
3. Record readings at the wetness level at which watering should stop.
4. Choose a pump-start threshold that is appropriate for the dry readings and a lower pump-stop threshold appropriate for the wet readings. Preserve a useful gap between them.
5. Change PUMP_ON_DRY_THRESHOLD and PUMP_OFF_WET_THRESHOLD and retest.
6. Repeat the test over multiple readings and watering cycles. Avoid leaving the pump unattended during calibration.
Because this sensor's reading is expected to fall as moisture increases, the dry/start threshold should normally be higher than the wet/stop threshold. If your sensor behaves in the opposite direction, verify its wiring and sensor type, then revise the control comparisons accordingly.
Repository structure
automatic-plant-irrigation/
├── README.md
├── PROJECT_REPORT.md
├── assets/
│   └── circuit-diagram.png
└── src/
    └── irrigation_controller.ino
Safety and practical considerations
- Check ratings first: Match the pump supply voltage to the pump's rated voltage. Ensure the supply can provide the pump's running and startup current, and that the relay contacts are rated for the motor load.
- Do not assume a small 9 V rectangular battery is suitable: Some pumps draw more current at startup than this type of battery can reliably provide. Use a suitable supply based on the pump datasheet.
- Keep water away from electronics: Place the Arduino, relay, breadboard, and exposed connections away from water. Use insulated connections and a suitable enclosure for any real installation.
- Use the correct relay logic: Confirm whether the relay is active-high or active-low. A mismatch can cause the pump to operate in the opposite state from the one intended.
- Protect the pump circuit: Follow the pump and relay manufacturers' recommendations for inductive-load suppression, fusing, and wiring. For a brushed DC motor, an appropriately rated flyback diode across the motor may be suitable; confirm this is compatible with the pump before fitting one.
- Do not power the pump from an Arduino pin: The relay contacts should switch a separate, correctly rated pump supply.
- Fail-safe limits are basic: The ADC-range check does not replace proper fault detection, a maximum pump-run timer, a water-level sensor, or physical supervision.
Possible future improvements
- Add a maximum continuous pump-run time and a cooldown interval.
- Add a water-reservoir level sensor to prevent dry running.
- Add an LCD or OLED to display moisture and pump status locally.
- Store calibration values so thresholds can be adjusted without editing the sketch.
- Add a manual override switch and an automatic/manual mode indicator.
- Log readings over time or add wireless monitoring.
- Use a weatherproof enclosure and a more robust power stage for a deployed system.
License
No license has been selected for this project yet. Add a LICENSE file before inviting others to reuse or redistribute the code. If you choose an open-source license, make sure it matches your intended permissions.
