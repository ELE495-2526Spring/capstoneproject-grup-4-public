#include <Arduino.h>

const int   ADC_PIN = A0;
const float VREF    = 5.0;
const float R1      = 10000.0;

const int SAMPLE_COUNT_PER_READ = 50;
const int FINAL_MEASURE_COUNT   = 10;
const float CONTACT_ADC_THRESHOLD = 1018.0;

float readAveragedADC() {
  long sum = 0;
  for (int i = 0; i < SAMPLE_COUNT_PER_READ; i++) {
    sum += analogRead(ADC_PIN);
    delay(2);
  }
  return sum / (float)SAMPLE_COUNT_PER_READ;
}

bool waitForContact() {
  int stableCount = 0;

  while (true) {
    float adc = readAveragedADC();

    if (adc < CONTACT_ADC_THRESHOLD) {
      stableCount++;
      if (stableCount >= 3) {
        return true;
      }
    } else {
      stableCount = 0;
    }

    delay(10);
  }
}

float adcToResistance(float adc) {
  float vout = (adc * VREF) / 1023.0;

  if (adc <= 0.5) {
    return 0.0;
  }

  if (adc >= 1022.5) {
    return -1.0;   // açık devre gibi
  }

  return R1 * (vout / (VREF - vout));
}

void doMeasurement() {
  waitForContact();

  float adcSum = 0.0;
  float r2Sum  = 0.0;
  int validCount = 0;

  for (int i = 0; i < FINAL_MEASURE_COUNT; i++) {
    float adc = readAveragedADC();
    float r2  = adcToResistance(adc);

    if (r2 >= 0.0) {
      adcSum += adc;
      r2Sum  += r2;
      validCount++;
    }

    delay(20);
  }

  if (validCount > 0) {
    float adcAvg  = adcSum / validCount;
    float voutAvg = (adcAvg * VREF) / 1023.0;
    float r2Avg   = r2Sum / validCount;

    Serial.print("ADC=");
    Serial.print(adcAvg, 1);
    Serial.print("  Vout=");
    Serial.print(voutAvg, 4);
    Serial.print(" V  R2=");

    if (r2Avg >= 1000.0) {
      Serial.print(r2Avg / 1000.0, 3);
      Serial.println(" kOhm");
    } else {
      Serial.print(r2Avg, 1);
      Serial.println(" Ohm");
    }
  } else {
    Serial.println("Gecerli olcum alinamadi.");
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(ADC_PIN, INPUT);
  Serial.println("Hazir. Olcum baslatmak icin 'b' gonder.");
}

void loop() {
  if (Serial.available() > 0) {
    char cmd = Serial.read();

    if (cmd == 'b') {
      Serial.println("Olcum basliyor...");
      doMeasurement();
      Serial.println("Olcum bitti. Tekrar baslatmak icin 'b' gonder.");
    }
  }
}