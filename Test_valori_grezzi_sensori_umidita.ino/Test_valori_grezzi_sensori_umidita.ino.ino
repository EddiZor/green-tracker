// --- CONFIGURAZIONE MULTIPLEXER E SENSORI ---
const int NUM_SENSORI = 16; // Numero totale di canali del 74HC4067

// Tabelle di calibrazione: un valore 'Secco' e un valore 'Umido' per ciascun canale (da C0 a C15)
// Nota: Il canale C0 è già calibrato con i tuoi valori (360 secco, 470 umido).
// Gli altri canali usano valori predefiniti di esempio che potrai affinare in seguito.
const int valoriSecco[NUM_SENSORI] = {
  360, 360, 360, 360, 360, 360, 360, 360,  // Canali da C0 a C7
  360, 360, 360, 360, 360, 360, 360, 360   // Canali da C8 a C15
};

const int valoriUmido[NUM_SENSORI] = {
  470, 470, 470, 470, 470, 470, 470, 470,  // Canali da C0 a C7
  470, 470, 470, 470, 470, 470, 470, 470   // Canali da C8 a C15
};

// Definizione dei pin dell'ESP8266
const int sigPin = A0;  // Pin analogico (ADC) collegato al pin SIG del multiplexer
const int pinS0 = D1;   // Pin di controllo S0 del 74HC4067
const int pinS1 = D2;   // Pin di controllo S1 del 74HC4067
const int pinS2 = D3;   // Pin di controllo S2 del 74HC4067
const int pinS3 = D4;   // Pin di controllo S3 del 74HC4067

// Funzione per selezionare il canale attivo sul multiplexer (da 0 a 15)
void selezionaCanale(int canale) {
  digitalWrite(pinS0, (canale & 0x01) ? HIGH : LOW);
  digitalWrite(pinS1, (canale & 0x02) ? HIGH : LOW);
  digitalWrite(pinS2, (canale & 0x04) ? HIGH : LOW);
  digitalWrite(pinS3, (canale & 0x08) ? HIGH : LOW);
}

void setup() {
  // Inizializzazione della seriale per il debug
  Serial.begin(115200);
  delay(1000);
  
  // Imposta i pin di indirizzamento del multiplexer come uscite digitali
  pinMode(pinS0, OUTPUT);
  pinMode(pinS1, OUTPUT);
  pinMode(pinS2, OUTPUT);
  pinMode(pinS3, OUTPUT);
  
  Serial.println("\n--- GreenTracker: Avvio Lettura Sensori Umidità ---");
}

void loop() {
  // Ciclo di scansione di tutti i canali del multiplexer
  for (int i = 0; i < NUM_SENSORI; i++) {
    
    // 1. Seleziona il canale corrente sul multiplexer
    selezionaCanale(i);
    delay(30); // Breve pausa per consentire la stabilizzazione del segnale analogico su A0
    
    // 2. Leggi il valore grezzo (raw) dal pin analogico
    int rawValue = analogRead(sigPin);
    
    // 3. Mappa il valore grezzo in percentuale (0-100%) usando la calibrazione specifica del canale
    int percentuale = map(rawValue, valoriSecco[i], valoriUmido[i], 0, 100);
    
    // 4. Limita rigorosamente il risultato tra 0% e 100% per evitare anomalie fuori scala
    percentuale = constrain(percentuale, 0, 100);
    
    // Stampa i risultati sul Monitor Seriale
    Serial.print("Canale C");
    Serial.print(i);
    Serial.print(" | Grezzo: ");
    Serial.print(rawValue);
    Serial.print(" | Umidità: ");
    Serial.print(percentuale);
    Serial.println("%");
    
    delay(100); // Piccola pausa tra una lettura e l'altra dei sensori
  }
  
  Serial.println("--------------------------------------------------");
  delay(5000); // Pausa di 5 secondi prima del ciclo successivo di letture
}