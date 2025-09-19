#include <Servo.h>
#define trigPin 10
#define echoPin 4
#define irSensorPin 3
#define servoPin 7

Servo myservo;
long duration;
int distance;

unsigned long lastAction = 0;
const unsigned long cooldown = 5000; // 5 sec lng muna
bool enabled = false;

void setup() {
  pinMode(irSensorPin, INPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  myservo.attach(servoPin);
  myservo.write(35); // servo starting pos at 35°
  Serial.begin(9600); 
  Serial.println("Waiting to START...");
}

void loop() {
  // para sa IR sensor 
  bool irDetected = digitalRead(irSensorPin) == LOW;  // LOW = object detected
  if (irDetected) {
    Serial.println("IR: Object Detected");
  } else {
    Serial.println("IR: Clear");
  }

  // para sa Ultrasonic
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH, 30000); // timeout 30ms
  if (duration == 0) {
    Serial.println("Ultrasonic: No Echo");
    distance = -1; // pag waley or invalid
  } else {
    distance = duration * 0.034 / 2;
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");
  }

  // para sa servo motor
  bool ultraDetected = (distance > 0 && distance < 20); // distance yung 20

  if (irDetected && ultraDetected) {
    if (millis() - lastAction > cooldown) {
      dispense();
      lastAction = millis();
    }
  }

  delay(300);
}

// pag nag dispense
void dispense() {
  Serial.println("Dispensing...");
  myservo.write(90);   // move from 30° → 90°
  delay(1000);
  myservo.write(30);   // end position at 30
  delay(500);
  Serial.println("Done Dispensing");
}
