void setup() {
  Serial.begin(115200);
  while(!Serial){;}
}
void loop() {
  if (Serial.available() > 0) {
    String data_got = Serial.readStringUntil('\n');
    data_got.trim();

    if (data_got == "CCS") {
      delay(500);
      Serial.println("CCS_OK");
    }
  }
}
