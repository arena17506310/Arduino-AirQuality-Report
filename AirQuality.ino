#include <DHT.h>
#include "Adafruit_CCS811.h"

#define DHTPIN A1
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

Adafruit_CCS811 ccs;

const int season = 1;    
const float pm25 = 70.0;  

float temperature;
float humidity;
int co2;
float environmentIndex;

void setup() {
  Serial.begin(9600);

  dht.begin();

  if (!ccs.begin()) {
    Serial.println("CCS811 센서 오류");
    while (1);
  }

  while (!ccs.available());
  delay(5000);

  Serial.println("환경지수 측정 시작");
}

void loop() {
  humidity = dht.readHumidity();
  temperature = dht.readTemperature();

  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("DHT 센서 읽기 실패");
    delay(1000);
    return;
  }

  if (ccs.available()) {
    if (!ccs.readData()) {
      co2 = ccs.geteCO2();
    } else {
      Serial.println("CO2 센서 오류");
      delay(1000);
      return;
    }
  }

  environmentIndex =
    (season * 152.12) +
    (co2 * 0.69) +
    (temperature * 6.12) +
    (humidity * 2.92) +
    (pm25 * 2.46) -
    592;

  Serial.println("==== 환경 데이터 ====");
  Serial.print("온도: ");
  Serial.print(temperature);
  Serial.println(" °C");

  Serial.print("습도: ");
  Serial.print(humidity);
  Serial.println(" %");

  Serial.print("CO2: ");
  Serial.print(co2);
  Serial.println(" ppm");

  Serial.print("환경지수: ");
  Serial.println(environmentIndex);

  Serial.println("=====================");
  delay(2000);
}
