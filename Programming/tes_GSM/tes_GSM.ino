static const int rxGSM = 19;
static const int txGSM = 18;
static const uint32_t baudGSM = 115200;

HardwareSerial gsmSerial(1);

void setup() {
  Serial.begin(115200);
  gsmSerial.begin(baudGSM, SERIAL_8N1, rxGSM, txGSM);

  Serial.println("Initializing...");
  delay(1000);
}

void loop() {
  while (Serial.available()) {
    gsmSerial.write(Serial.read());
  }
  while (gsmSerial.available()) {
    Serial.write(gsmSerial.read());
  }
}
