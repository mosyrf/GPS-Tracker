
const int slideSW1 = 32;
const int slideSW2 = 33;
const int pushSW1 = 34;
const int pushSW2 = 35;

const int LED_BUILTIN = 2;

void setup() {
  //start serial connection
  Serial.begin(115200);
  //configure pin 2 as an input and enable the internal pull-up resistor
  pinMode(slideSW1, INPUT);
  pinMode(slideSW2, INPUT);
  pinMode(pushSW1, INPUT);
  pinMode(pushSW2, INPUT);

  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {

  int valSS1 = digitalRead(slideSW1);
  int valSS2 = digitalRead(slideSW2);
  int valPS1 = digitalRead(pushSW1);
  int valPS2 = digitalRead(pushSW2);

  Serial.print("Nilai Slide Switch 1: ");
  Serial.println(valSS1);

  Serial.print("Nilai Slide Switch 2: ");
  Serial.println(valSS2);

  Serial.print("Nilai Push Switch 1: ");
  Serial.println(valPS1);

  Serial.print("Nilai Push Switch 2: ");
  Serial.println(valPS2);

  Serial.println();

  if (valSS1 && valSS2 && valPS1 && valPS2 == HIGH) {
    digitalWrite(LED_BUILTIN, LOW);
  } else {
    digitalWrite(LED_BUILTIN, HIGH);
  }

  delay(500);
}
