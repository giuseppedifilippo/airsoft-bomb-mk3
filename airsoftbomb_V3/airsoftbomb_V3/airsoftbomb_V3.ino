/*Main per questo progetto in questo file sono solo contenute le variabili globali e il menù di selezione modalità
DISPOTIVO CHE FUNGE DA VARI TIPI DI OBIETTIVO PER VARIE GIOCATE SOFTAIR
*/

#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include <EEPROM.h>
#include <Wire.h>
#include <DFRobotDFPlayerMini.h>

//inizializza istanza lcd
LiquidCrystal_I2C lcd(0x27, 20, 4);
LiquidCrystal_I2C lcd1(0xf1, 16,2);
LiquidCrystal_I2C lcd_arr[2] = {lcd, lcd1};
#define BUZZER_PIN 7
#define SIRENA 12
//PARAMETRI PER IL TASTIERINO ALFANUMERICO
const byte ROWS = 4;  //four rows
const byte COLS = 4;  //four columns
//define the symbols on the buttons of the keypads
char hexaKeys[ROWS][COLS] = {
  { '3', '2', 'A', '1' },
  { '9', '8', 'C', '7' },
  { '#', '0', 'D', '*' },
  { '6', '5', 'B', '4' }
};

//array conenenti i pin per le righe e colonne dei tasti del tastierino
byte rowPins[ROWS] = { 26, 27, 28, 29 };
byte colPins[COLS] = { 30, 31, 32, 33 };
//funzione che inizializza l'oggetto del tastierino
Keypad customKeypad = Keypad(makeKeymap(hexaKeys), rowPins, colPins, ROWS, COLS);


//VARIABILI UNIVERSALI PER IL TIMER (valori in millisecondi)
const unsigned long MINUTO = 60000;
unsigned long timerStart = 0;
unsigned long timerDuration = 0;
bool timerRunning = false;
bool timerDone = false;
int minuti = 0;
int inputTimer(bool secondi = false);

//VARIABILI GLOBALI PER LA LETTURA/SCRITTURA IN EEPROM
unsigned int defuseTime = 20000;  //tempo in ms per il disinnesco


//Variabili per il sistema di input
bool check = false;
String inputBuffer = "";
String forbidden = "*#ABCD";  //caratteri da ignorare per certe sequenze di input

// ---- PIN CONFIGURATION ----
const int BTN_PIN[3] = { 45, 46, 47 };
const char* BTN_NAME[3] = { "AMERICA", "CINA", "RUSSIA" };

//ARRAY DELLE VARIE MODALITà
char* modes[] = {
  "       BOMBA       ",
  "      PRESIDIO     ",
  "       NITRO(wip)  ",
  "  CERCA&DISTRUGGI  ",
  "     COUNTDOWN     ",
  "     UPLINK(wip)   ",
  "       SIRENA      "
  "    IMPOSTAZIONI   ",
};


int index = 0;
void setup() {
  Serial.begin(115200);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(SIRENA, OUTPUT);
  for (int i = 0; i < 3; i++) {
    pinMode(BTN_PIN[i], INPUT_PULLUP);  // Pullup interno: LOW = premuto
  }
  lcd.init();
  lcd.noCursor();
  lcd.backlight();
  initProgressBarChars();
  lcd.clear();
  delay(50);
  lcd.print("Difilippo");
  scrivi("Industries &", 0, 1);
  scrivi("Benassi", 0, 2);
  scrivi("Productions", 0, 3);
  delay(2000);
  menu();
}

void loop() {
  aggiornaSirena();
  char customKey = customKeypad.getKey();
  if (customKey == '#' && index < 7) {
    index += 1;
    beep();
    scrivi(modes[index], 0, 1);
  } else if (customKey == '*' && index >= 1) {
    beep();
    index -= 1;
    scrivi(modes[index], 0, 1);
  } else if (customKey == 'A') {
    beep();
    switch (index) {
      case 0:
        bomba();
        break;
      case 1:
        presidio();
        break;
      case 2:
        nitro();
        break;
      case 3:
        cerca_e_distruggi();
        break;
      case 4:
        timer();
        break;
      case 5:
        uplink();
        break;
      case 6:
        manSirena();
        break;
      case 7:
        impostazioni();
        break;
    }
  }
}























/*                                                                          
                                                                                
                                                                                
                      .....................................                     
                    ..-+++++++++++++++++++++++++++++++++++-..                   
                   ..=#######*-+*+==#*+*###################=..                  
                  .:+########:+%%%#::+#*:*+*################+:.                 
                ..-*########+.=%%#=:.=*=.=#+=**##############*-..               
               ..=#*########*.::::::::::.-=-.*+=###############=..              
              .:+############::::::.::::.::::=-:+=##############+..             
            ..-*#############-:::::::::::::::::-*:+##############*:..           
           ..=###############:::::::::::::::::::::+################=..          
           ..=*##############:::::::::::::::::::::+################+..          
            ..-*####*########=::::::::::::::::::::=###############=..           
              .:+#############-:::::::::::::::::::=#############*-..            
               ..=*############+:::::::::::::::::.*############+:.              
                ..:*############*::::::::::::::::-############=..               
                  ..+############=::::::::::::::.*##########*-..                
            .:..   ..-###########+.:::::::::::::-##########+:.     ..           
            .:*+==-:..:*#########+:::::::::::::.+#########=.....:-=..           
             .=**+=--...+########=:::::::::::::.########*-..:-=+**-.            
             .:*+...:-...-#######=:::::::::::::-#######*:..:-:..=+..            
         .:-=+**::+==--:..:===++*+.:::::::::::.***+++==....:-==-.**+-:.         
          .-=+*-.++:-=++**++==----:::::::::::::::---===++++*=-=*:-**+=:.        
              ..=*--=.:-=.=+:+=-*==+++*++++**+++*+=====--:==:--+=.:.            
              .:*=.=:-.=.:--.-.::-=:-.--:-:=*---:-.-.:.:-.=:---:*-.             
              .-+*++*==-=:-.-.:-.+--:-.-.+:=*--=.::.-.-.=----+=+*=.             
                 .:--=++***+*+=+=--*-+-=:--**=--+-*++=*+**++==-:.               
                       ...::----====+++++++++++====---::...                     
                                 ...-=-==--==:..                                
                                   .:+######=..                                 
                                    ..=###*-..                                  
                                     ..-*+:.                                    
                                       .:..                                     
                                        ..                                      
                                                                                
 */
