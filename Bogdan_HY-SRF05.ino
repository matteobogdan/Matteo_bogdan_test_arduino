#define TRIG_PIN 10
#define ECHO_PIN 9
#define Max_distance 500

#define Sensor_Led  7

const unsigned long delta = 5000;  //variabile costante
unsigned long now;//variabile tempo attuale
unsigned long old_millis = 0;  //variabile tempo di riferimento 


void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(Sensor_Led, INPUT);
}
long readDistanceCM() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH);
  long distance = duration * 0.034 / 2;
  return distance;
}
//calcolo livelli 0-5
int Livelli(long distance) {/*Nome della funzione: Liveli
Parametro in ingresso: long distance, la distanza rilevata dal sensore
Valore restituito: 0, 1, 2 o 3, il frame da mostrare sulla matrice*/
  if (distance < 5) return 6;
  else if (distance < 100) return 5;
  else if (distance < 200) return 4;
  else if (distance < 300) return 3;
  else if (distance < 400) return 2;
  else if (distance < 500) return 1;
  else return 0;
}

void gestisciLivello(int livello) {
  switch(livello) {
    case 0:
      // molto lontano
      analogWrite(Sensor_Led, 200);
      Serial.println(livello);
    
      break;
    case 1:
      analogWrite(Sensor_Led, 150);
      Serial.println(livello);
    
       break;
    case 2:
      // lontano
      analogWrite(Sensor_Led, 100);
      Serial.println(livello);
      
      break;
    case 3:
      analogWrite(Sensor_Led, 80);
      Serial.println(livello);
       
       break;

    case 4:
      analogWrite(Sensor_Led, 50);
      Serial.println(livello);
       

      break;
    case 5:
      analogWrite(Sensor_Led, 20);
      Serial.println(livello);
      
       break;

    case 6:
      analogWrite(Sensor_Led, 0);
      Serial.println(livello);

      break;
  }
}

void loop() {  //legge la distanza in loop
  // put your main code here, to run repeatedly:
  now = millis();
  /*if(now>=old_millis+delta){  //if creato per far partire il ciclo dopo un tot tempo
  old_millis=now; */     //assegno new a old millis per salvare il tempo per rifare il ciclo con il vaolre aggiornato
  long distanza = readDistanceCM();   // leggi il sensore
  int livello = Livelli(distanza);    // converte in livello
  gestisciLivello(livello);           // azione sul livello
  delay(1000);                         // piccolo ritardo
//}
}