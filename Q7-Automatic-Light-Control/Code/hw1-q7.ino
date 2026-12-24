
const int ldrPin = A0;
const int ledPin = 9;
const int buzzerPin = 7;

const int lightOffThreshold = 1000;
bool wasOff = false;

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  digitalWrite(buzzerPin, LOW);
}

void loop() {
  int lightValue = analogRead(ldrPin);

  int brightness = map(lightValue, 0, 1023, 255, 0);
  brightness = constrain(brightness, 0, 255);

  bool isOff = (lightValue >= lightOffThreshold);

  if (isOff) {
    analogWrite(ledPin, 0);

    if (!wasOff) {
      digitalWrite(buzzerPin, HIGH);
      delay(200);
      digitalWrite(buzzerPin, LOW);
    }
  } else {
    analogWrite(ledPin, brightness);
  }

  wasOff = isOff;
  delay(50);
}
