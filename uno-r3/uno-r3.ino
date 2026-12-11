const int potPins[5] = {A0, A1, A2,A3,A4};

void setup() {
  Serial.begin(9600); // Kecepatan baudrate komunikasi serial ke ESP32
}

void loop() {
  // Baca nilai ketiga potensiometer (0 - 1023)
  int val1 = analogRead(potPins[0]);
  int val2 = analogRead(potPins[1]);
  int val3 = analogRead(potPins[2]);
  int val4 = analogRead(potPins[3]);
  int val5 = analogRead(potPins[4]);

  // Kirim data terformat CSV ke ESP32
  Serial.print(val1);
  Serial.print(",");
  Serial.print(val2);
  Serial.print(",");
  Serial.println(val3);
  Serial.print(",");
  Serial.println(val4);
  Serial.print(",");
  Serial.println(val5);


  delay(30); // Jeda pengiriman agar serial buffer stabil
}
