//se tieni premuto il pulsante la sirena suona serve per allertare la gente al parcheggio

void manSirena() {
  pulisciescrivi("tenere premuto giallo",0,0);
  scrivi("per suonare",0,1);
  scrivi("B per tornare al",0,2);
  scrivi("menu",0,3);
  while (true) {
    bool pressed = (digitalRead(BTN_PIN[1]) == LOW);
    char customKey = customKeypad.getKey();
    if (customKey == 'B') {
      menu();
      return;
    }
    if (pressed) {
      digitalWrite(SIRENA, HIGH);
    } else {
      digitalWrite(SIRENA, LOW);
    }
  }
}