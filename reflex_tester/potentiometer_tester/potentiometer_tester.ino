const int potPin = A0;
const int ledPin = 9;     // LED (PWM pin)
const int buzzerPin = 8;  // passive buzzer: + leg to pin 8, - leg to GND

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int potValue = analogRead(potPin);              // 0–1023
  int level = map(potValue, 0, 1023, 0, 255);     // 0–255
  analogWrite(ledPin, level);

  if (level >= 150) {
    tone(buzzerPin, 300);   // beep at 440 Hz (note A)
  } else {
    noTone(buzzerPin);      // stop beeping
  }

  Serial.print("Pot: ");
  Serial.print(potValue);
  Serial.print("  Level: ");
  Serial.println(level);
  delay(50);
}
