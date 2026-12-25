#include <Servo.h>

Servo servo;
int angle = 90;                       // NEW: remember where the servo is
//int SW = 4;
int LEFT_LED = 7;
int UP_LED = 2;
int RIGHT_LED = 12;
int DOWN_LED = 13;
bool lastClicked = false;
bool leftOn = false, upOn = false, rightOn = false, downOn = false;   // CHANGED: one memory per LED
const int LOW_T = 300;
const int HIGH_T = 700;

void setup() {
  servo.attach(9);
//  pinMode(SW, INPUT_PULLUP);
  pinMode(LEFT_LED, OUTPUT);
  pinMode(UP_LED, OUTPUT);
  pinMode(RIGHT_LED, OUTPUT);
  pinMode(DOWN_LED, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int x = analogRead(A0);
  int y = analogRead(A1); // reading of y-axis

//  bool pressed = digitalRead(SW) == LOW;
  Serial.println(x);
  Serial.println(y);
    
//  if(pressed && !lastClicked){
   if (x < LOW_T)  { leftOn  = !leftOn;  digitalWrite(LEFT_LED,  leftOn);  }
    if (y < LOW_T)  { upOn    = !upOn;    digitalWrite(UP_LED,    upOn);    }
    if (x > HIGH_T) { rightOn = !rightOn; digitalWrite(RIGHT_LED, rightOn); }
    if (y > HIGH_T) { downOn  = !downOn;  digitalWrite(DOWN_LED,  downOn);  }
//  }
//  lastClicked = pressed;
//  delay(20); 
   
  if (abs(x - 512) > 60) {           //ignore the small wobble near the centre
    angle += map(x, 0, 1023, -3, 3); //push further = turns faster
  }
  angle = constrain(angle, 0, 180);   //stay inside the servo's limits

//  Serial.print("angle");
//  Serial.println(angle);
  servo.write(angle);
  delay(5);
}
