// gestion barrled-8, - 13/03/26
// Manip de 6 leds (DDRB / PORTB)
 
const byte ledPins[] = {8,9,10,11,12,13};
const byte nbLeds = sizeof(ledPins);
byte ledPattern = 0;
int i = 1; // nombre de décalages (shift)
const unsigned long onTime  = 500;
const unsigned long offTime = 500;

unsigned long prevmil = 0; // Previous Millis

byte currentLed = 0;
byte sox = 0b000000;
bool ledState = false;
bool running = true;

void setup() {
  for (byte i = 0; i < nbLeds; i++) {
    pinMode(ledPins[i], OUTPUT);
    Serial.begin(115200); Serial.println("\n");

    DDRB=0b111111; // PORTB entièrement défini comme sortie
    PORTB=0b000000;
  }
}

byte shiftOnX(int value, int shift){
  // décalage de "value" sur "shift" bits
  int pos=0;
  byte portb=0b000000;
  if (value < 0b111111 && shift < 7) {
    portb = value;
  }
  else {
    Serial.println("conditions hors limites");
    return; // conditions "hors limites"
  }
   
  while (pos < shift){
    if (portb > 0b111110) { portb = 0b000000; }
    portb = 1 << pos++;
  }
  return portb;
  
}


void loop() {
  
  unsigned long curmil = millis();

  if (running && curmil - prevmil > onTime){
    
    prevmil = curmil;
    if (i > 6){
      i=1;
      }      
    else {
      sox = shiftOnX(sox,i);
      Serial.print("portb (shiftOnX dans loop()): "); Serial.println(sox); 
      PORTB = sox;  
      i++;
    }
  }

}

/*
// incrémentation sous forme d'affichage de patterns binaires

void loop() {
  
  unsigned long curmil = millis();

  if (running && curmil - prevmil > onTime){
    
    prevmil = curmil;
    
    if (ledPattern > 0b111110) { // si > 63 (soit 2^6-1)
      ledPattern=0;
    }
    else {
      PORTB = ledPattern++;  
    }
    Serial.print("PORTB : "); Serial.println(PORTB);
    if (PORTB==0b000011){
      Serial.println("DETECTION VAL 3 (000011)");
      running = true ;
    }
      if (PORTB==0b001000){
      Serial.println("DETECTION VAL 8 (001000)");
      running = false ;
    }
    
  }


}
*/
