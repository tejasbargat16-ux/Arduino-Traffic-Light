int red = 10;
int yellow = 9;
int green = 8;
 
void setup() {
  pinMode(red, OUTPUT);
  pinMode(yellow, OUTPUT);
  pinMode(green, OUTPUT);
}
 
void loop() {
  digitalWrite(green, HIGH);   // Go
  delay(5000);
  digitalWrite(green, LOW);
 
  digitalWrite(yellow, HIGH);  // Ready
  delay(2000);
  digitalWrite(yellow, LOW);
 
  digitalWrite(red, HIGH);     // Stop
  delay(5000);
  digitalWrite(red, LOW);
}
