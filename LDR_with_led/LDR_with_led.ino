void setup() {
  // put your setup code here, to run once:
  pinMode(13, OUTPUT);
  Serial.begin(9600);
}

//natural light = 630 baseline
//bright light close to LDR is >= 900
void loop() {
  // put your main code here, to run repeatedly:
  int brightness = analogRead(A0);
  Serial.println(brightness);
  if(brightness >= 800){
    digitalWrite(13, HIGH);
    delay(200);
    digitalWrite(13, LOW);
    delay(200);
  }
  
}
