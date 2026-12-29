#include <EEPROM.h>

const bool SIMULIERE_ERR = false;     // true = MOVE/JOINT wird mit ERR beantwortet
const unsigned long FAHRZEIT = 2000;  // ms, tut so als wuerde er fahren
const int START = 2;                  // Byte 0-1 = Laenge des Logs

char zeile[128];
byte pos = 0;
uint16_t laenge = 0;

void speichern(const char* text) {
  if (START + laenge + strlen(text) + 1 > EEPROM.length()) return; // voll
  for (const char* p = text; *p; p++) EEPROM.update(START + laenge++, *p);
  EEPROM.update(START + laenge++, '\n');
  EEPROM.put(0, laenge);
}

void verarbeiten() {
  if (strcmp(zeile, "LOG") == 0) {
    Serial.println(F("--- LOG ---"));
    for (uint16_t i = 0; i < laenge; i++) Serial.write(EEPROM.read(START + i));
    Serial.println(F("--- ENDE ---"));
    return;
  }
  if (strcmp(zeile, "CLEAR") == 0) {
    laenge = 0;
    EEPROM.put(0, laenge);
    Serial.println(F("Log geloescht"));
    return;
  }

  speichern(zeile);

  bool bekannt = strncmp(zeile, "MOVE ", 5) == 0;
  if (strncmp(zeile, "JOINT ", 6) == 0) {
    int achse = atoi(zeile + 6);
    bekannt = achse >= 1 && achse <= 6;
  }

  delay(FAHRZEIT);
  if (bekannt && !SIMULIERE_ERR) Serial.println(F("OK"));
  else Serial.println(F("ERR"));
}

void setup() {
  Serial.begin(9600);
  EEPROM.get(0, laenge);
  if (laenge > EEPROM.length() - START) laenge = 0; // neues EEPROM
}

void loop() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n') {
      zeile[pos] = '\0';
      if (pos > 0) verarbeiten();
      pos = 0;
    } else if (c != '\r' && pos < sizeof(zeile) - 1) {
      zeile[pos++] = c;
    }
  }
}