#include <Servo.h>

#define trigPin 8
#define echoPin 9

long duration;
int distance;

Servo myservo;

int calculateDistance()
{
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;

  return distance;
}

void setup()
{
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  myservo.attach(12);
  Serial.begin(9600);
}

void loop()
{
  int i;

  // Sweep from 15° to 165°
  for (i = 15; i <= 165; i++)
  {
    myservo.write(i);
    delay(15);
    calculateDistance();

    Serial.print(i);
    Serial.print(",");
    Serial.print(distance);
    Serial.print(".");
  }

  // Sweep back from 165° to 15°
  for (i = 165; i >= 15; i--)
  {
    myservo.write(i);
    delay(15);
    calculateDistance();

    Serial.print(i);
    Serial.print(",");
    Serial.print(distance);
    Serial.print(".");
  }
}