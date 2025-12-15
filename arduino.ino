#include <OneWire.h>
#include <DallasTemperature.h>
#include <EEPROM.h>
#include "DHT.h"


// Pin definitions
#define LIGHT_PIN A0
#define DHTPIN 5 
const int TipPin = 2;  
const int buzzerPin = 7; 
#define ONE_WIRE_BUS 8
#define FIREPIN A1
const int ledPin = 10;

#define DHTTYPE DHT11 


// EEPROM addresses
#define MAGIC_ADDR      0
#define MAGIC_VALUE     0x42
#define HIGH_TEMP_ADDR  1
#define HIGH_LIGHT_ADDR 5
#define LOW_TEMP_ADDR   9
#define LOW_LIGHT_ADDR  13
#define HIGH_HUMID_ADDR  17
#define LOW_HUMID_ADDR  21

// Hardware objects
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);
DHT dht(DHTPIN, DHTTYPE);

// Record tracking variables
float highestTemp = -100.0;
float lowestTemp = 1000.0;   
float highestLight = 0.0;
float lowestLight = 1000.0; 
float highestHumid = 0.0;
float lowestHumid = 1000.0;
int counter = 0;

// Current sensor readings
volatile float currentTemp = 0.0;
volatile float currentLight = 0.0;
volatile float humidity = 1.0;
volatile int fireSensor = 0;


// Event flags
volatile bool sensorReadFlag = false;
volatile bool displayUpdateFlag = false;

// Timer counters
volatile uint16_t sensorTimerCount = 0;
volatile uint16_t displayTimerCount = 0;
const uint16_t SENSOR_INTERVAL = 500;   
const uint16_t DISPLAY_INTERVAL = 1000;



void timer2_compa_handler() {
  sensorTimerCount++;
  displayTimerCount++;
  
  if (sensorTimerCount >= SENSOR_INTERVAL) {
    sensorReadFlag = true;
    sensorTimerCount = 0;
  }
  
  if (displayTimerCount >= DISPLAY_INTERVAL) {
    displayUpdateFlag = true;
    displayTimerCount = 0;
  }
  
}

ISR(TIMER2_COMPA_vect) {
  timer2_compa_handler();
}


void setup() {
  sensors.begin();



  dht.begin();

  Serial.begin(9600);
  delay(2000);  // Give serial time to initialize
  Serial.println("Setup starting...");

  
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(TipPin, OUTPUT);
   
  timerSetup();
  Serial.println("Timer setup complete");

  loadEEPROMData();
  delay(1000);
  readSensors();
  updateDisplay();
}

void loop() {

  if (sensorReadFlag) {
    readSensors();
    checkAndUpdateRecords();
    controlLED();
    sensorReadFlag = false;
  }
  
  if (displayUpdateFlag) {
    updateDisplay();
    displayUpdateFlag = false;
  }
}

void readSensors() {
//  Serial.println("READ SENSORS");
  currentLight = analogRead(LIGHT_PIN);
//  Serial.println(currentLight);
  sensors.requestTemperatures();
  currentTemp = sensors.getTempCByIndex(0); 
  humidity = dht.readHumidity();
  fireSensor = analogRead(FIREPIN);
}

void checkAndUpdateRecords() {
  if (currentTemp > highestTemp) {
    highestTemp = currentTemp;
    EEPROM.put(HIGH_TEMP_ADDR, highestTemp);
  }
  if (currentTemp < lowestTemp) {
    lowestTemp = currentTemp;
    EEPROM.put(LOW_TEMP_ADDR, lowestTemp);
  }
  if (currentLight > highestLight) {
    highestLight = currentLight;
    EEPROM.put(HIGH_LIGHT_ADDR, highestLight);
  }
  if (currentLight < lowestLight) {
    lowestLight = currentLight;
    EEPROM.put(LOW_LIGHT_ADDR, lowestLight);
  }
  if(humidity > highestHumid || isnan(highestHumid))
  {
    highestHumid = humidity;
    EEPROM.put(HIGH_HUMID_ADDR, highestHumid);
  }
    if(humidity < lowestHumid || isnan(lowestHumid))
  {
    lowestHumid = humidity;
    EEPROM.put(LOW_HUMID_ADDR, lowestHumid);
  }
}

void controlLED() {
  if (currentLight < 400) {
    digitalWrite(ledPin, HIGH);
  } else {
    digitalWrite(ledPin, LOW);
  }
}
void updateDisplay() {
  /*
  Serial.println("----------------------------------------------");
  Serial.print("Light: ");
  Serial.println(currentLight);
  Serial.print("TOP Light: ");
  Serial.println(highestLight);
  Serial.print("LOW Light: ");
  Serial.println(lowestLight);
  Serial.print("Temperature: ");
  Serial.println(currentTemp);
  Serial.print("TOP Temperature: ");
  Serial.println(highestTemp);
  Serial.print("LOW Temperature: ");
  Serial.println(lowestTemp);
  Serial.print("Humidity: ");
  Serial.println(humidity);
  Serial.print("TOP Humidity: ");
  Serial.println(highestHumid);
  Serial.print("LOW Humidity: ");
  Serial.println(lowestHumid);*/

/*
  Serial.println(
  "----------------------------------------------\n"
  "Light: " + String(currentLight) + "\n"
  "TOP Light: " + String(highestLight) + "\n"
  "LOW Light: " + String(lowestLight) + "\n"
  "Temperature: " + String(currentTemp) + "\n"
  "TOP Temperature: " + String(highestTemp) + "\n"
  "LOW Temperature: " + String(lowestTemp) + "\n"
  "Humidity: " + String(humidity) + "\n"
  "TOP Humidity: " + String(highestHumid) + "\n"
  "LOW Humidity: " + String(lowestHumid) + "\t"
);*/

  Serial.print(currentLight);
  Serial.print(",");
  Serial.print(highestLight);
  Serial.print(",");
  Serial.print(lowestLight);
  Serial.print(",");
  Serial.print(currentTemp);
  Serial.print(",");
  Serial.print(highestTemp);
  Serial.print(",");
  Serial.print(lowestTemp);
  Serial.print(",");
  Serial.print(humidity);
  Serial.print(",");
  Serial.print(highestHumid);
  Serial.print(",");
  Serial.println(lowestHumid); // println at the end


    if (fireSensor <= 100)
  {
  //  Serial.println("FIRE FIRE FIRE");
    digitalWrite(buzzerPin, HIGH);
  } else
    digitalWrite(buzzerPin, LOW);
    if( currentTemp >=25)
    {
      digitalWrite(TipPin, HIGH);
    }
    else
    digitalWrite(TipPin, LOW);
}

void loadEEPROMData() {
  if (EEPROM.read(MAGIC_ADDR) == MAGIC_VALUE) {
    EEPROM.get(HIGH_TEMP_ADDR, highestTemp);
    EEPROM.get(LOW_TEMP_ADDR, lowestTemp);
    EEPROM.get(HIGH_LIGHT_ADDR, highestLight);
    EEPROM.get(LOW_LIGHT_ADDR, lowestLight);
    EEPROM.get(HIGH_HUMID_ADDR, highestHumid);
    EEPROM.get(LOW_HUMID_ADDR, lowestHumid);
  } else {
    EEPROM.write(MAGIC_ADDR, MAGIC_VALUE);
    EEPROM.put(HIGH_TEMP_ADDR, highestTemp);
    EEPROM.put(LOW_TEMP_ADDR, lowestTemp);
    EEPROM.put(HIGH_LIGHT_ADDR, highestLight);
    EEPROM.put(LOW_LIGHT_ADDR, lowestLight);
    EEPROM.put(HIGH_HUMID_ADDR, highestHumid);
    EEPROM.put(LOW_HUMID_ADDR, lowestHumid);
  }
}

void timerSetup() {
  noInterrupts();
  
  TCCR2A = 0;
  TCCR2B = 0;
  TCNT2 = 0;
  
  // Set compare match register for 1ms (1000 Hz)
  // Timer2 is 8-bit, so we use different prescaler
  // Formula: (16MHz / (prescaler * frequency)) - 1
  // (16000000 / (128 * 1000)) - 1 = 124
  OCR2A = 124;
  
  // Configure Timer2
  TCCR2A |= (1 << WGM21);   // CTC mode
  TCCR2B |= (1 << CS22) | (1 << CS20);  // 128 prescaler
  TIMSK2 |= (1 << OCIE2A);  // Enable compare interrupt
  
  interrupts();
}