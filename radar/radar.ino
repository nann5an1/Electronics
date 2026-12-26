#include <Stepper.h>

const int STEPS = 2048;   
const int TRIG = 5;
const int ECHO = 6;
const int BUZZER = 13;
Stepper motor(STEPS, 9, 11, 10, 8); //(IN1-> 3 are pairs and IN2->4 are pairs so in this case 9->11 and 10->8 are pairs respectively)

void setup() {
  // put your setup code here, to run once:
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  motor.setSpeed(10);
  Serial.begin(9600);
}

void loop() {
  // put your main code here, to run repeatedly:

  motor.step(512);                       // forward a quarter turn
  delay(500);
  motor.step(-512);                      // back a quarter turn
  delay(500);
  
  noTone(BUZZER);
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);            
  digitalWrite(TRIG, HIGH);       
  delayMicroseconds(10);        
  digitalWrite(TRIG, LOW);        
  
  long time = pulseIn(ECHO, HIGH, 30000); //                                                                                   the sonic detects how long of HIGH and the ECHO returns the time
  int cm = time * 0.034 / 2;
  Serial.println(cm);
  
  if(cm > 0 && cm <= 15){
    Serial.println("hit");
    tone(BUZZER, 1000);
  }
  delay(500);
}
