static const int rxGSM = 19;
static const int txGSM = 18;
static const uint32_t baudGSM = 115200;

HardwareSerial gsmSerial(1);

// Push Button Pins
const int buttonSendSMS = 36;  // Tombol untuk kirim SMS
const int buttonCall = 39;     // Tombol untuk panggilan

// Debounce variables
unsigned long lastDebounceTimeSMS = 0;
unsigned long lastDebounceTimeCall = 0;
const unsigned long debounceDelay = 100;

bool lastButtonStateSMS = HIGH;
bool lastButtonStateCall = HIGH;

void setup() {
  Serial.begin(115200);
  gsmSerial.begin(baudGSM, SERIAL_8N1, rxGSM, txGSM);

  pinMode(buttonSendSMS, INPUT_PULLUP);
  pinMode(buttonCall, INPUT_PULLUP);

  Serial.println("Initializing...");
}

void loop() {
  // Forward Serial Monitor to GSM
  while (Serial.available()) {
    gsmSerial.write(Serial.read());
  }

  // Forward GSM response to Serial Monitor
  while (gsmSerial.available()) {
    Serial.write(gsmSerial.read());
  }
  // Handle Send SMS Button
  bool readingSMS = digitalRead(buttonSendSMS);
  if (readingSMS != lastButtonStateSMS) {
    lastDebounceTimeSMS = millis();
  }

  if ((millis() - lastDebounceTimeSMS) > debounceDelay) {
    if (readingSMS == LOW) {
      sendSMSWithLocation();
    }
  }
  lastButtonStateSMS = readingSMS;

  // Handle Call Button
  bool readingCall = digitalRead(buttonCall);
  if (readingCall != lastButtonStateCall) {
    lastDebounceTimeCall = millis();
  }

  if ((millis() - lastDebounceTimeCall) > debounceDelay) {
    if (readingCall == LOW) {
      makeCall();
    }
  }
  lastButtonStateCall = readingCall;
}

// Function to send SMS with Google Maps link
void sendSMSWithLocation() {
  float latitude = 1.021036;  // Contoh koordinat (Jakarta)
  float longitude = 104.068377;
  //https://www.google.com/maps?q=1.021036,104.068377
  String message = "My location: https://www.google.com/maps?q=" + String(latitude, 6) + "," + String(longitude, 6);

  gsmSerial.println("AT+CMGF=1");  // Set SMS mode to text
  delay(2000);
  gsmSerial.println("AT+CMGS=\"+6281364297549\"");  // Ganti dengan nomor tujuan
  delay(2000);
  gsmSerial.println(message);
  delay(2000);
  gsmSerial.write((char)26);  // Ctrl+Z untuk mengirim SMS
}

// Function to make a call
void makeCall() {
  gsmSerial.println("ATD+62895376541479");  // Ganti dengan nomor tujuan
  delay(2000);
  //Serial.println("Making a call...");
}
