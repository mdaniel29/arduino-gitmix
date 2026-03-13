// 13/03/26 : clignotement successif de 6 leds

int ledpin[] = {8,9,10,11,12,13};
int interval1 = 500;
int interval2 = 1000;
unsigned long debouncetime = millis();
int ledstate, cpt = 0;

void setup() {
  for (int i=0; i<6; i++){
    pinMode(ledpin[i], OUTPUT);
  }
  Serial.begin(115200);
  
}

void checktime(int interval) {
  int response;
  return response = millis()-interval;
}

void loop() {
     
      if (millis() - debouncetime < interval1){
        ledstate = HIGH;
        digitalWrite(ledpin[cpt], ledstate);
      }
      
      else if ((millis() - debouncetime < interval2)){
        digitalWrite(ledpin[cpt], LOW);
      }
           
      else {  // debouncetime > interval2
        debouncetime = millis();
        cpt++;  
        if (cpt > 5){ cpt=0; }
      }
      
  }
  
