#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 oled(128, 64, &Wire, -1);   // 128 wide, 64 tall screen

const int PIR = 2;
const int FAN = 13;
int lastMotion = -1;                 // EDIT 1: new, at the top with PIR and FAN


void setup() {
  // put your setup code here, to run once:
  pinMode(PIR, INPUT);
  pinMode(FAN, OUTPUT);
  Serial.begin(9600);
  Wire.begin();
  Wire.setWireTimeout(3000, true);   // give up after 3 ms instead of waiting forever
  oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);   // start the screen at address 0x3C
  oled.setTextSize(2);                       // bigger text
  oled.setTextColor(SSD1306_WHITE);    
}


void loop() {
  int motion = digitalRead(PIR);
  Serial.println(motion);

  if (motion != lastMotion) {        // EDIT 2: only redraw when it changed
    oled.clearDisplay();
    oled.setCursor(0, 0);
    oled.println(motion ? "MOTION!" : "quiet");
    oled.display();
    lastMotion = motion;             // EDIT 3: remember the new state
    }
 
  digitalWrite(FAN, motion ? HIGH : LOW);         // same as your if/else, shorter (optional)

  delay(50);                         // EDIT 4: a small pause also stops the Serial flood
}
