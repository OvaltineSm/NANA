#define S0 10
#define S1 11
#define S2 12
#define S3 13
#define OUT_PIN 5
#define LED 7

#include <Servo.h>
Servo myservo;

// Motor pins
#define IN1 3
#define IN2 2
#define ENA 4

void setup() {
  Serial.begin(9600);

  // TCS230 pins
  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);
  pinMode(OUT_PIN, INPUT);
  pinMode(LED, OUTPUT);
  digitalWrite(LED, HIGH);

  // TCS230 scaling 100%
  digitalWrite(S0, HIGH);
  digitalWrite(S1, HIGH);

  // Servo
  myservo.attach(9);
  myservo.write(0); // start position

  // Motor pins
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENA, OUTPUT);
}

unsigned long readFreq(bool s2, bool s3) {
  digitalWrite(S2, s2);
  digitalWrite(S3, s3);
  delay(20);

  unsigned long pulse = pulseIn(OUT_PIN, LOW, 50000);
  if (pulse == 0) return 0;

  return 1000000UL / pulse; // frequency in Hz
}

void loop() {
  unsigned long redFreq   = readFreq(LOW, LOW);
  unsigned long blueFreq  = readFreq(LOW, HIGH);
  unsigned long greenFreq = readFreq(HIGH, HIGH);

  int R = map(redFreq, 0, 150000, 0, 255);
  int G = map(greenFreq, 0, 150000, 0, 255);
  int B = map(blueFreq, 0, 150000, 0, 255);

  Serial.print("R: "); Serial.print(R);
  Serial.print("  G: "); Serial.print(G);
  Serial.print("  B: "); Serial.println(B);

  // Detect Blue
  if (B > G + 30 && B > R + 30) {
    Serial.println("Blue detected!");

    // Servo → 40°
    myservo.write(40);
    delay(500);

    // Motor forward
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    analogWrite(ENA, 90);

    delay(6000);

    // Motor stop
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    analogWrite(ENA, 0);

    // Servo return to 0°
    myservo.write(0);
    delay(500);

  } 
  // Detect other colors (Red or Green)
  else if ((R > G + 30 && R > B + 30) || (G > B + 30 && G > R + 30)) {
    Serial.println("Red or Green detected!");

    // Motor forward only
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    analogWrite(ENA, 90);

    delay(6000);

    // Motor stop
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    analogWrite(ENA, 0);
  }

  delay(500);
}
