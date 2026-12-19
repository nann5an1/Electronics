void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  //don't need pinmode for A0 since the analog pins read by default
  pinMode(2, OUTPUT);
  pinMode(4, OUTPUT);
  pinMode(7, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  int level = analogRead(A0); //read from the sensor
  Serial.println(level);

  digitalWrite(2, LOW);          // turn all off first
  digitalWrite(4, LOW);
  digitalWrite(7, LOW);
  
  digitalWrite(2, level > 300 ? HIGH : LOW);
  digitalWrite(4, level > 500 ? HIGH : LOW);
  digitalWrite(7, level > 700 ? HIGH : LOW);

 delay(300);
}
