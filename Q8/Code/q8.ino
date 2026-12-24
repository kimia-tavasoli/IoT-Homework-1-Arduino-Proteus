
#include <Servo.h>
const int POT_PIN = A0;
const int SERVO_PIN = 9;
const int GREEN_LED = 6;
const int RED_LED = 5;
const int BUZZER = 8;
const unsigned long CHECK_INTERVAL = 10000UL;
const unsigned long FEED_DURATION = 5000UL;
const int WEIGHT_THRESHOLD = 500;
Servo gateServo;
enum SystemState {
  WAITING,
  FEEDING,
  LOW_FOOD
};
SystemState currentState = WAITING;
unsigned long lastCheck = 0;
unsigned long feedingStart = 0;
unsigned long lastRead = 0;
void setup() {
  Serial.begin(9600);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  gateServo.attach(SERVO_PIN);
  gateServo.write(0);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER, LOW);
  lastCheck = millis() - CHECK_INTERVAL;
  Serial.println("Aquarium Feeding System Started");
}
void loop() {
  unsigned long currentTime = millis();
  if (currentState == WAITING) {
    if (currentTime - lastCheck >= CHECK_INTERVAL) {
      lastCheck = currentTime;
      int weight = analogRead(POT_PIN);
      Serial.print("Container Weight: ");
      Serial.println(weight);
      if (weight >= WEIGHT_THRESHOLD) {
        Serial.println("Food is enough. Opening gate.");
        gateServo.write(90);
        digitalWrite(GREEN_LED, HIGH);
        digitalWrite(RED_LED, LOW);
        digitalWrite(BUZZER, LOW);
        feedingStart = currentTime;
        currentState = FEEDING;
      }
      else {
        Serial.println("Low food! Warning.");
        gateServo.write(0);
        digitalWrite(GREEN_LED, LOW);
        digitalWrite(RED_LED, HIGH);
        tone(BUZZER, 1000);
        currentState = LOW_FOOD;
      }
    }
  }
  else if (currentState == FEEDING) {
    if (currentTime - feedingStart >= FEED_DURATION) {
      Serial.println("Closing gate.");
      gateServo.write(0);
      digitalWrite(GREEN_LED, LOW);
      currentState = WAITING;
    }
  }
  else if (currentState == LOW_FOOD) {
    if (currentTime - lastRead >= 200) {
      lastRead = currentTime;
      int weight = analogRead(POT_PIN);
      if (weight >= WEIGHT_THRESHOLD) {
        Serial.println("Container refilled.");
        noTone(BUZZER);
        digitalWrite(RED_LED, LOW);
        lastCheck = currentTime;
        currentState = WAITING;
      }
    }
  }
}
