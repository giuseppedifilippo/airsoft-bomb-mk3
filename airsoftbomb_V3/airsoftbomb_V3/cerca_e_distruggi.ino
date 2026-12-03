/*MODALITà CERCA E DISTRUGGI
il team di attacco porta con se la bomba che dovono piazzare e armarla in uno dei due siti disponibili
entro la scadere del tempo, la squadra di difesa deve impedire l' armamento, 
nel caso che la bomba venga piazzata la squadra di difesa deve disarmare la bomba entro la scadere 
del timer di detonazione, sarebbe meglio se implemento la radio altrimenti non ha senso la giocata*/

void cerca_e_distruggi() {

  KeyState state = IDLE;
  unsigned long pressStart = 0;

  unsigned long val = 0;  // ms di pressione in tempo reale
  scrivi("tempo", 0, 0);
  scrivi("partita", 0, 1);
  int tmp = inputTimer();


  unsigned long GAME_DURATION = MINUTO * tmp;  //tempo totale della partita
  Serial.println(GAME_DURATION);
  pulisciescrivi("timer", 0, 0);
  scrivi("detonazione", 0, 1);
  delay(1000);
  int minuti_det = inputTimer();  // tempo del detonatore
                                  //tempo necessario per disinnescare la bomba
  scrivi("tempo", 0, 0);
  scrivi("disinnesco", 0, 1);
  unsigned long defuseTime = 1000 * inputTimer(true);  //tempo in ms per il disinnesco
  //finta sequena di armamento, basta premere 7 tasti a caso e la bomba si arma, giusto per fare una cosa stile CS
  const char allowed[] = "ABCD0123456789*#";
  int count = 0;
  lcd.setCursor(0, 1);

  // questo loop si uccupa countdown della partita se viene attivata la bomba, il loop passa a quello della detonazione
  preGame(5000);
  unsigned long gameStartTime = millis();
  while (true) {
    aggiornaSirena();
    unsigned long elapsed = millis() - gameStartTime;
    unsigned long remaining = (elapsed < GAME_DURATION)
                                ? GAME_DURATION - elapsed
                                : 0;
    aggiornaCountdown(remaining);
    if (elapsed > GAME_DURATION) {
      // BOMBA NON PIANTATA PARTITA TERMINATA VINCE SQUADRA DIFESA
      printVincitore("DIFESA");
      attesa(10000);
      menu();
      return;
    }
    if (count == 1) {
      //lcd.clear();
      scrivi("ARMAMENTO", 0, 3);
      lcd.setCursor(count, 1);
    }
    char customKey = customKeypad.getKey();
    if (!customKey) {
      continue;
    } else {
      Serial.println(customKey);
      lcd.setCursor(count, 2);
      lcd.print(customKey);
      tone(BUZZER_PIN, 800, 100);
      count += 1;
    }
    if (count > 7) {
      lcd.setCursor(0, 3);
      lcd.clear();
      printStatoBomba("ARMATA");
      gameStartTime = millis();
      GAME_DURATION = MINUTO * minuti_det;
      break;  // attivare il conto alla rovescia
    }
  }

  //questo loop viene attivato solo se la bomba viene piantata
  while (true) {
    aggiornaSirena();
    bool pressed = (digitalRead(BTN_PIN[1]) == LOW);
    unsigned long elapsed = millis() - gameStartTime;
    unsigned long remaining = (elapsed < GAME_DURATION)
                                ? GAME_DURATION - elapsed
                                : 0;
    aggiornaCountdown(remaining);
    if (elapsed < GAME_DURATION && digitalRead(BTN_PIN[1]) == LOW) {
      switch (state) {

        case IDLE:
          if (pressed) {
            pressStart = millis();
            val = 0;
            state = PRESSED;
            Serial.println("⏬ Pulsante premuto...");
          }
          break;

        case PRESSED:
          // Aggiorna e stampa "val" ogni ciclo di loop
          val = millis() - pressStart;
          Serial.println(val);
          updateProgressBar(val, defuseTime);
          if (val > defuseTime) {
            printVincitore("DIFESA");
            printStatoBomba("DISINNESCATA");
            timerDone = true;
            timerRunning = false;
            tone(BUZZER_PIN, 1000, 2000);
            attesa(4000);
            menu();
            return;
          }


          /*if (!pressed) {
            state = IDLE; 
            
            updateProgressBar(0, defuseTime);
            ticker(remaining);
          }*/
      }
    } else if (!pressed) {
      val = 0;
      updateProgressBar(0, defuseTime);
      state = IDLE;
      ticker(remaining);
    }


    //LA BOMBA è ESPLOSA SQUADRA ATTACCO VINCE
    if (elapsed > GAME_DURATION) {
      printVincitore("ATTACCO");
      printStatoBomba("ESPLOSA");
      attesa(10000);
      menu();
      return;
    }
  }
}
