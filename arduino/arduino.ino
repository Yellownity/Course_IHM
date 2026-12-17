#include <IRremote.h>
#include <LiquidCrystal.h>
LiquidCrystal lcd(7, 8, 9, 10, 11, 12);  //Pins où on va connecter l'écran (RS, E, D4, D5, D6, D7)
// Broche de réception IR
const int pinIR = 2;

// Convertit un code IR en chiffre (-1 si le code est inconnu)
String codeVersChiffre(uint32_t code) {
  switch (code) {
    case 0xF30CFF00UL: return "1";  
    case 0xE718FF00UL: return "2"; 
    case 0xA15EFF00UL: return "3";
    case 0xF708FF00UL: return "4";
    case 0xE31CFF00UL: return "5";
    case 0xA55AFF00UL: return "6";
    case 0xBF40FF00UL: return "pause";
    case 0xB946FF00UL : return "plus";
    case 0xEA15FF00UL: return "moins";
    default:           return "-1";
  }
}

void setup() {
  Serial.begin(9600);
  IrReceiver.begin(pinIR, ENABLE_LED_FEEDBACK);
  lcd.begin(16, 2);   //on initialise l'écran
}

void loop() {
  if (IrReceiver.decode()) {
    // Ignore les répétitions envoyées quand on reste appuyé
    if (!(IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT)) {
      uint32_t code = IrReceiver.decodedIRData.decodedRawData;
      String chiffre = codeVersChiffre(code);

      Serial.print("Code : 0x");
      Serial.print(code, HEX);
      Serial.print("  ->  chiffre : ");
      Serial.println(chiffre);

      lcd.clear();                 //efface le message affiché
      lcd.setCursor(3, 0);          //Place le pointeur sur la colonne 0, ligne 0
      lcd.write("Result : ");      //écrit le message 
      lcd.setCursor(6, 1);         //Place le pointeur sur la colonne 0, ligne 1
      lcd.write(chiffre);    //écrit le message              //attente 3.5 secondes
      
    }

    // Prêt pour la prochaine réception
    IrReceiver.resume();
  }               //efface le message affiché
}


}