
1. Discovery
	Fragt: "Achse X, bist du da?" (PING)	Antwortet mit ID und Status (PONG_OK oder Fehlercode).
2. Diagnose
	Fragt: "Welche Sensorik hängt dran und ist sie bereit?" (CHECK_HW)	Prüft Endschalter, Encoder, Treiber. Sendet Bitmaske/Liste zurück (z. B. ENC_OK, LIMIT_OK).
3. Provisioning
	Sendet Paket mit Toleranzen, Speed, Limits & Gear-Ratio (CONFIG_DATA).	Speichert Werte im RAM, bestätigt Empfang (CONFIG_ACK) und aktiviert Motortreiber.
4. Homing
	Gibt Startsignal: "Achse X, jetzt homen!" (START_HOME)	Fährt Homing-Sequenz. Meldet bei Erfolg HOMED_OK (oder HOME_ERR bei Timeout).
5. Nächste Achse
