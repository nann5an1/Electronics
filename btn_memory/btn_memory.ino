int count = 0;
int BUTTON = 2;
int LED = 13;

bool lastPressed = false;            // was it pressed last round?
unsigned long lastClickedTime = 0;   // time of the last click

void setup() {
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(LED, OUTPUT);
}

void loop() {
  bool pressed = (digitalRead(BUTTON) == LOW);
 
  if (pressed && !lastPressed) {     // a NEW click only
    count++;
    lastClickedTime = millis();      // remember when
  }
  lastPressed = pressed;
  delay(20);                         // ignore button shake

  // clicked at least once, and 2 s of silence
  if (count > 0 && millis() - lastClickedTime >= 2000) {
    for (int i = 0; i < count; i++) {
      digitalWrite(LED, HIGH);
      delay(300);
      digitalWrite(LED, LOW);
      delay(300);
    }
    count = 0;                       
  }
}
