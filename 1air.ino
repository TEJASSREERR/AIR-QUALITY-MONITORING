#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <DHT.h>
char auth[] = "NQYLjIetjpwfosXAQFs-gYQobq6odaWT"; //Enter your Blynk Auth token
char ssid[] = "iotairpolution"; //Enter your WIFI SSID
char pass[] = "12345678"; //Enter your WIFI Password
int gas = A0;
int sensorThreshold = 100;
#define DHTPIN 2 //Connect Out pin to D4 in NODE MCU
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);
#define RELAY_PIN_1 D3 //D3 Relay
void sendSensor()
{
  float t = dht.readTemperature(); // or dht.readTemperature(true) for Fahrenheit
if (isnan(h) || isnan(t)) {
Serial.println("Failed to read from DHT sensor!");
return;
}
int analogSensor = analogRead(gas);
Blynk.virtualWrite(V2, analogSensor);
Serial.print("Gas Value: ");
Serial.println(analogSensor);
Blynk.virtualWrite(V0, t);
Blynk.virtualWrite(V1, h);
Serial.print("Temperature : ");
Serial.print(t);
Serial.print(" Humidity : ");
Serial.println(h);
}
void setup()
{
Serial.begin(115200);
pinMode(RELAY_PIN_1, OUTPUT);
digitalWrite(RELAY_PIN_1, LOW);
dht.begin();
timer.setInterval(100L, sendSensor);
}
void loop()
{
Blynk.run();
timer.run();
float h = dht.readHumidity();
float t = dht.readTemperature(); // or dht.readTemperature(true) for Fahrenheit
int gasValue = analogRead(gas);
if(gasValue>950)
{
  Serial.println("Bad Air");
digitalWrite(RELAY_PIN_1,HIGH);
delay(1000);
Blynk.logEvent("pollution_alert","Bad Air");
delay(5000);
digitalWrite(RELAY_PIN_1, LOW);
}
if(t>40)
{
delay(2000);
digitalWrite(RELAY_PIN_1,HIGH);
Blynk.logEvent("temp_alert","Temp above 40 degree");
delay(5000);
digitalWrite(RELAY_PIN_1, LOW);
}
}