int scoreCount = 0;
int BTNYELLOW = 2;
int BTNGREEN = 4; 
int BTNRED = 7;
int LEDYELLOW = 8;
int LEDGREEN = 12;
int LEDRED = 13;
int LEDS[3] = {LEDYELLOW, LEDGREEN, LEDRED};
int BUTTONS[3] = {BTNYELLOW, BTNGREEN, BTNRED};
bool lastPressed = false;
bool gameOver = false;
int gameRounds = 0;
int digitDisplay = 0;

//COLOR -> (ledPin)IN -> (btnPin)OUT
//YELLOW ->  8 > 2
//GREEN -> 12 -> 4
//RED -> 13 -> 7
struct ColorPair {
    int ledPin;
    int btnPin;
};

constexpr ColorPair PAIRS[] = {
    {8, 2},   // Yellow
    {12, 4},  // Red
    {13, 7}   // Green
};


void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  randomSeed(analogRead(A5));
  pinMode(BTNYELLOW, INPUT_PULLUP);
  pinMode(BTNGREEN, INPUT_PULLUP);
  pinMode(BTNRED, INPUT_PULLUP);
  pinMode(LEDYELLOW, OUTPUT);
  pinMode(LEDGREEN, OUTPUT);
  pinMode(LEDRED, OUTPUT);
  //program stop after total count
}

void loop() {
  // put your main code here, to run repeatedly:
    if(gameOver) return;
  
    int timeRandom = random(300, 800);
    int ledRandom = random(0, 3);

    Serial.print("timeRandom: ");
    Serial.println(timeRandom);
    Serial.print("ledRandom: ");
    Serial.println(ledRandom);
    
    delay(timeRandom);                          // wait first
    digitalWrite(LEDS[ledRandom], HIGH);        // LED on during the window

    //take input from button (1.5 second window)
    unsigned long start = millis();
    bool answered = false;
    while(millis() - start < 1500 && !answered){
       for(int i = 0; i < 3; i++){
          bool pressed = (digitalRead(BUTTONS[i]) == LOW);
          if(pressed && colorPairCheck(LEDS[ledRandom], BUTTONS[i])){  //pressed + matches the led's pin
             scoreCount++;
             answered = true;
             break;
          }
          else if(pressed && !colorPairCheck(LEDS[ledRandom], BUTTONS[i])){  //pressed + wrong colour
             scoreCount--;
             answered = true;
             break;
          }
       }
    }
    digitalWrite(LEDS[ledRandom], LOW);         // LED off

    digitDisplay = constrain(scoreCount, 0, 9);
    if(scoreCount == 10){
      digitDisplay = 1;
    }
    gameRounds++;
    Serial.print("scoreCount: ");
    Serial.println(scoreCount);

    // wait until the finger is lifted (so one long press isn't read twice)
    while(digitalRead(BTNYELLOW) == LOW || digitalRead(BTNGREEN) == LOW || digitalRead(BTNRED) == LOW){}

    if(gameRounds == 10){
      gameOver = true;
      Serial.println("GAME OVER");
    }
}

//check if the pressed btn matches the released ledColor
bool colorPairCheck(int ledPin, int btnPin){
  for(int i = 0; i < 3; i++){
    if(PAIRS[i].ledPin == ledPin && PAIRS[i].btnPin == btnPin)
      return true;
  }
  return false;
}

//display score counts
void display(){
  
}
