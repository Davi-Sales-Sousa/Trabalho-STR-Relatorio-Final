#include <LiquidCrystal.h>
#include "DHT.h"

DHT dht(7, DHT22);
//LiquidCrystal lcd(12, 11, 5, 4, 3, 2);
LiquidCrystal lcd(12, 11, 2, 3, 4, 5);

const int fanPin = 8;
const int tempDecreasePin = A4;
const int tempIncreasePin = A5;

const int humidifierPin = 9;
const int humidityDecreasePin = A2;
const int humidityIncreasePin = A3;

const int ledPin = 13;

float goalTemp = 23.0;
float goalHumidity = 60.0;

float humidity = 0.0;
float temp = 0.0;

void setup() {
  
  pinMode(tempDecreasePin, INPUT_PULLUP); // temp -
  pinMode(tempIncreasePin, INPUT_PULLUP); // temp +

  pinMode(humidityDecreasePin, INPUT_PULLUP); // umid -
  pinMode(humidityIncreasePin, INPUT_PULLUP); // umid +

  pinMode(fanPin, OUTPUT); // ventilador
  pinMode(humidifierPin, OUTPUT); // umidificador

  // contraste LCD
  pinMode(6, OUTPUT);
  analogWrite(6, 110);

  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("temp");
  lcd.setCursor(0, 1); 
  lcd.print("umid");

  dht.begin();

  Serial.begin(19200);

  delay(2000);

  // Serial.println("read_sensor_t,read_input_t,display_t,toggle_fan_hum_t");
}

void display_info() {
  // unsigned long startTime = micros(); 
  
  lcd.setCursor(0, 0);
  lcd.print(String(temp) + "C => " + String(goalTemp) + "C");
  lcd.setCursor(0, 1);
  lcd.print(String(humidity) + "% => " + String(goalHumidity) + "%");
  
  // unsigned long endTime = micros();
  // unsigned long duration = endTime - startTime;
  // Serial.print(duration);
  // Serial.print(',');
}

void read_sensor() {
  // unsigned long startTime = micros(); 

  static unsigned long lastRead = 0;
  unsigned long now = millis();
  if (now - lastRead < 2000) {
    // unsigned long endTime = micros();
    // unsigned long duration = endTime - startTime;
    // Serial.print(duration);
    // Serial.print(',');
    return;
  } 
  lastRead = now;
  
  humidity = dht.readHumidity();
  temp = dht.readTemperature();

  // unsigned long endTime = micros();
  // unsigned long duration = endTime - startTime;
  // Serial.print(duration);
  // Serial.print(',');
}

void read_input() {
  // unsigned long startTime = micros(); 

  static int prevStateTempDecrease = HIGH;
  static int prevStateTempIncrease = HIGH;
  static int prevStateHumidityDecrease = HIGH;
  static int prevStateHumidityIncrease = HIGH;

  int currentStateTempDecrease = digitalRead(tempDecreasePin);
  int currentStateTempIncrease = digitalRead(tempIncreasePin);
  int currentStateHumidityDecrease = digitalRead(humidityDecreasePin);
  int currentStateHumidityIncrease = digitalRead(humidityIncreasePin);

  if (prevStateTempDecrease == HIGH && currentStateTempDecrease == LOW && goalTemp < 40.0) goalTemp += 1.0;
  if (prevStateTempIncrease == HIGH && currentStateTempIncrease == LOW && goalTemp > 10.0) goalTemp -= 1.0;
  if (prevStateHumidityDecrease == HIGH && currentStateHumidityDecrease == LOW && goalHumidity < 100.0) goalHumidity += 5.0;
  if (prevStateHumidityIncrease == HIGH && currentStateHumidityIncrease == LOW && goalHumidity > 10.0) goalHumidity -= 5.0;

  prevStateTempDecrease = currentStateTempDecrease;
  prevStateTempIncrease = currentStateTempIncrease;
  prevStateHumidityDecrease = currentStateHumidityDecrease;
  prevStateHumidityIncrease = currentStateHumidityIncrease;

  // unsigned long endTime = micros();
  // unsigned long duration = endTime - startTime;
  // Serial.print(duration);
  // Serial.print(',');
}

void write_outputs() {
  // unsigned long startTime = micros(); 

  if (temp > goalTemp) {
    digitalWrite(fanPin, HIGH);
  } else digitalWrite(fanPin, LOW);


  static int prevHumidifierStatus = humidity < goalHumidity;
  int currentHumidifierStatus = humidity < goalHumidity;

  if (prevHumidifierStatus != currentHumidifierStatus) {
    digitalWrite(humidifierPin, HIGH);
    delay(200);
    digitalWrite(humidifierPin, LOW); 
  }
  prevHumidifierStatus = currentHumidifierStatus;


  // unsigned long endTime = micros();
  // unsigned long duration = endTime - startTime;
  // Serial.println(duration);
}

void loop() {
  read_sensor();
  read_input();
  display_info();
  write_outputs();
}