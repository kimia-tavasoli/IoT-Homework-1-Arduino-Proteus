
#include <Keypad.h>
#include <Servo.h>

const byte ROWS = 4;
const byte COLS = 3;

char keys[ROWS][COLS] = {
  {'1','2','3'},
  {'4','5','6'},
  {'7','8','9'},
  {'*','0','#'}
};

byte rowPins[ROWS] = {9,8,7,6};
byte colPins[COLS] = {5,4,3};

Keypad keypad = Keypad(makeKeymap(keys),rowPins,colPins,ROWS,COLS);

Servo myServo;

const int servoPin = 10;
const int buzzerPin = 11;
const int greenLED = 12;
const int redLED = 13;

String password = "1234";
String entered = "";
String newPassword = "";

int mode = 0;

void setup() {
  Serial.begin(9600);

  myServo.attach(servoPin);
  myServo.write(0);

  pinMode(buzzerPin,OUTPUT);
  pinMode(greenLED,OUTPUT);
  pinMode(redLED,OUTPUT);

  digitalWrite(greenLED,LOW);
  digitalWrite(redLED,LOW);

  Serial.println("Smart Locker Ready");
  Serial.println("Enter Password:");
}

void wrongPassword() {
  digitalWrite(redLED,HIGH);
  digitalWrite(greenLED,LOW);

  tone(buzzerPin,1000,500);
  delay(700);

  digitalWrite(redLED,LOW);
  entered = "";

  Serial.println("Wrong Password");
}

void unlockDoor() {
  digitalWrite(greenLED,HIGH);
  digitalWrite(redLED,LOW);

  myServo.write(90);

  Serial.println("Access Granted");

  delay(5000);

  myServo.write(0);
  digitalWrite(greenLED,LOW);

  entered = "";

  Serial.println("Door Locked");
}

void loop() {
  char key = keypad.getKey();

  if (key == NO_KEY) {
    return;
  }

  if (mode == 0) {
    if (key == '*' && entered.length() == 0) {
      mode = 1;
      Serial.println("Enter Current Password:");
      return;
    }

    if (key >= '0' && key <= '9') {
      if (entered.length() < 4) {
        entered += key;
      }
    }

    if (key == '#') {
      if (entered.length() == 4) {
        if (entered == password) {
          unlockDoor();
        } else {
          wrongPassword();
        }
      } else {
        entered = "";
      }
    }
  }

  else if (mode == 1) {
    if (key >= '0' && key <= '9') {
      if (entered.length() < 4) {
        entered += key;
      }
    }

    if (key == '#') {
      if (entered == password && entered.length() == 4) {
        entered = "";
        mode = 2;
        Serial.println("Enter New Password:");
      } else {
        wrongPassword();
        mode = 0;
        Serial.println("Password Change Cancelled");
      }
    }
  }

  else if (mode == 2) {
    if (key >= '0' && key <= '9') {
      if (newPassword.length() < 4) {
        newPassword += key;
      }
    }

    if (key == '#') {
      if (newPassword.length() == 4) {
        password = newPassword;
        newPassword = "";
        entered = "";
        mode = 0;

        Serial.println("Password Changed");
      } else {
        newPassword = "";
      }
    }
  }
}
