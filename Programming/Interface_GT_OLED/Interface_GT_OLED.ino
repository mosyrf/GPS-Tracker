#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME680.h>
#include <RTClib.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

#define SEALEVELPRESSURE_HPA (1013.25)

Adafruit_SH1106G display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
Adafruit_BME680 bme;  
RTC_DS3231 rtc;

unsigned long previousMillis = 0;
const long interval = 1000;  

float lastTemperature = -1000;  
float lastHumidity = -1000;
float lastPressure = -1000;
float lastGas_Resistance = -1000;
float lastAltitude = -1000;

DateTime lastTime;

void setup(void) {
  Serial.begin(115200);
  Serial.println(F("Hello! SH110X OLED Test"));

  // Initialize display
  if (!display.begin(0x3C)) {  // Address 0x3C for 128x64
    Serial.println(F("SSD1306 allocation failed"));
  }
  display.display();
  delay(2000);
  display.clearDisplay();

  // Initialize BME680
  if (!bme.begin()) {
    Serial.println("Could not find a valid BME680 sensor, check wiring!");
    while (1)
      ;
  }

  // Set up oversampling and filter initialization
  bme.setTemperatureOversampling(BME680_OS_8X);
  bme.setHumidityOversampling(BME680_OS_2X);
  bme.setPressureOversampling(BME680_OS_4X);
  bme.setIIRFilterSize(BME680_FILTER_SIZE_3);
  bme.setGasHeater(320, 150);  // 320*C for 150 ms

  // Initialize RTC
  if (!rtc.begin()) {
    Serial.println("Couldn't find RTC");
    while (1)
      ;
  }

  if (rtc.lostPower()) {
    Serial.println("RTC lost power, let's set the time!");
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }
  display.setTextColor(SH110X_WHITE);
  display.setTextSize(1);
  Serial.println(F("Initialized"));
}

void loop() {
  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;

    DateTime now = rtc.now();
    if (!bme.performReading()) {
      Serial.println("Failed to perform reading :(");
      return;
    }

    display.clearDisplay();

    // Update temperature if it has changed
    if (bme.temperature != lastTemperature) {
      display.setCursor(0, 0);
      display.print("Temp: ");
      display.print(bme.temperature);
      display.println(" C");
      lastTemperature = bme.temperature;
    }

    // Update humidity if it has changed
    if (bme.humidity != lastHumidity) {
      display.setCursor(0, 12);
      display.print("Humidity: ");
      display.print(bme.humidity);
      display.println(" %");
      lastHumidity = bme.humidity;
    }

    // Update pressure if it has changed
    if (bme.pressure != lastPressure) {
      display.setCursor(0, 22);
      display.print("Pressure: ");
      display.print(bme.pressure / 100.0);
      display.println(" hPa");
      lastPressure = bme.pressure;
    }

    if (bme.gas_resistance != lastGas_Resistance) {
      display.setCursor(0, 32);
      display.print("Gas: ");
      display.print(bme.gas_resistance / 100.0);
      display.println(" kOhm");
      lastGas_Resistance = bme.gas_resistance;
    }

    if (bme.readAltitude(SEALEVELPRESSURE_HPA) != lastAltitude) {
      display.setCursor(0, 42);
      display.print("Altitude: ");
      display.print(bme.readAltitude(SEALEVELPRESSURE_HPA));
      display.println(" m");
      lastAltitude = bme.readAltitude(SEALEVELPRESSURE_HPA);
    }

    // Update time if it has changed
    if (now != lastTime) {
      display.setCursor(0, 52);
      display.print("Time: ");
      display.print(now.hour(), DEC);
      display.print(':');
      display.print(now.minute(), DEC);
      display.print(':');
      display.print(now.second(), DEC);
      lastTime = now;
    }

    display.display();
  }
}