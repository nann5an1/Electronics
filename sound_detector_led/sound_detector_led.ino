void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
//  pinMode(2, INPUT);
  pinMode(13, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  int soundLevel = analogRead(A0);
   Serial.println(soundLevel);
  if (abs(soundLevel - 410) > 20) {        // 410 = your quiet number
    digitalWrite(13, HIGH);
    delay(200);                           
    digitalWrite(13, LOW);// only prints when there's a sound
  }
 
}
