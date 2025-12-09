# GreenhouseManagmentV4

Pin definitions:
LIGHT_PIN — A0 Analog input for light sensor
DHTPIN — 5 Digital pin for DHT11 temperature/humidity sensor
TipPin — 2 Digital input for transistor
buzzerPin — 7 Digital output for buzzer
ONE_WIRE_BUS — 8 OneWire bus pin (e.g., DS18B20 temperature sensor)
FIREPIN — A1 Analog input for flame/fire sensor
ledPin — 10 Digital output for LED indicator

EEPROM layout

Address : 0
Size: 1 byte
Name: Magic_Value
Explanation : Indicates valid EEPROM data

1-4
4 bytes
HIGH_TEMP_ADDR
Highest recorded temperature

5-8
4 bytes
HIGH_LIGHT_ADDR
Highest recorded light level

9-12
4 bytes
LOW_TEMP_ADDR
Lowest recorded temperature

13-16
4 bytes
LOW_LIGHT_ADDR
Lowest recorded light level

17-20
4 bytes
HIGH_HUMID_ADDR
Highest recorded humidity level

21-25
4 bytes
LOW_HUMID_ADDR
Lowest recorded humidity level


Interrupt instructions:

1. Function: `ISR(TIMER2_COMPA_vect)`
- Increments counter variables
- Sets `sensorReadFlag` every 500ms
- Sets `displayUpdateFlag` every 500ms
