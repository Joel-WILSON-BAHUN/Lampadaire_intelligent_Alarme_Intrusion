/*
=========================================================
        PROJET MULTIMODE : LAMPADAIRE / ALARME / SIRENE
---------------------------------------------------------
Appareil multifonction basé sur Arduino Uno.

Modes disponibles :
    MODE 1 : Lampadaire intelligent (double bip + extinction auto)
    MODE 2 : Alarme anti-intrusion (sirène tant que présence)
    MODE 3 : Sirène permanente (une détection = sirène infinie)

Fonctionnalités communes :
- Détection par capteur ultrason HC-SR04
- Mesure stabilisée (moyenne sur plusieurs lectures)
- LED d’éclairage + clignotement selon mode
- Sirène type police (montée/descente de fréquence)
- Affichage série détaillé
=========================================================
*/

//=========================================================
// Sélection du mode
//=========================================================

#define MODE 3    // Choisir 1, 2 ou 3

//=========================================================
// Déclaration des broches
//=========================================================

// LED
const int ledBlanche = 8;
const int ledBleue   = 13;
const int ledVerte   = 11;

// Buzzer
const int buzzer = 4;

// Capteur ultrason
const int trigPin = 6;
const int echoPin = 7;

//=========================================================
// Variables globales
//=========================================================

unsigned long dernierDetect = 0;
unsigned long delaiExtinction = 1000;
bool dejaBip = false;

// Pour le MODE 3
bool intrusionPermanente = false;

//=========================================================
// Initialisation
//=========================================================

void setup() {

    pinMode(ledBlanche, OUTPUT);
    pinMode(ledBleue, OUTPUT);
    pinMode(ledVerte, OUTPUT);

    pinMode(buzzer, OUTPUT);

    pinMode(trigPin, OUTPUT);
    pinMode(echoPin, INPUT);

    Serial.begin(9600);

    Serial.println("=== SYSTEME MULTIMODE ARDUINO ===");
    Serial.print("Mode actif : ");
    Serial.println(MODE);
}

//=========================================================
// Mesure de distance stabilisée (moyenne sur 5 lectures)
//=========================================================

long getDistance() {

    long somme = 0;

    for(int i=0; i<5; i++){
        digitalWrite(trigPin, LOW);
        delayMicroseconds(2);

        digitalWrite(trigPin, HIGH);
        delayMicroseconds(10);
        digitalWrite(trigPin, LOW);

        long duration = pulseIn(echoPin, HIGH, 25000); // timeout sécurité
        long distance = duration * 0.034 / 2;

        somme += distance;
        delay(10);
    }

    return somme / 5;
}

//=========================================================
// Gestion des LED
//=========================================================

void allumerLampadaire() {
    digitalWrite(ledBlanche, HIGH);
    digitalWrite(ledBleue, HIGH);
    digitalWrite(ledVerte, HIGH);
}

void eteindreLampadaire() {
    digitalWrite(ledBlanche, LOW);
    digitalWrite(ledBleue, LOW);
    digitalWrite(ledVerte, LOW);
}

void clignotementLED() {
    digitalWrite(ledBlanche, HIGH);
    digitalWrite(ledBleue, HIGH);
    digitalWrite(ledVerte, HIGH);
    delay(120);
    digitalWrite(ledBlanche, LOW);
    digitalWrite(ledBleue, LOW);
    digitalWrite(ledVerte, LOW);
    delay(120);
}

//=========================================================
// Double bip (MODE 1)
//=========================================================

void bipDouble() {
    tone(buzzer, 3000); delay(120);
    noTone(buzzer);     delay(80);
    tone(buzzer, 3000); delay(120);
    noTone(buzzer);
}

//=========================================================
// Sirène type police (MODE 2 et 3)
//=========================================================

void sirenePolice() {

    // montée
    for(int f=1000; f<=4000; f+=80){
        tone(buzzer, f);
        delay(15);
    }

    // descente
    for(int f=4000; f>=1000; f-=80){
        tone(buzzer, f);
        delay(10);
    }
}

//=========================================================
// Mode 2 : Alarme anti-intrusion
//=========================================================

void modeAlarmeIntrusion(long distance){

    if(distance < 100){
        clignotementLED();
        sirenePolice();
    } else {
        noTone(buzzer);
        eteindreLampadaire();
    }
}

//=========================================================
// Mode 3 : Sirène permanente
//=========================================================

void modeSirenePermanente(long distance){

    if(distance < 100){
        intrusionPermanente = true;
    }

    if(intrusionPermanente){
        clignotementLED();
        allumerLampadaire();
        sirenePolice();
    }
}

//=========================================================
// Mode 1 : Lampadaire intelligent
//=========================================================

void modeLampadaire(long distance){

    if(distance < 100){

        allumerLampadaire();

        if(!dejaBip){
            bipDouble();
            dejaBip = true;
        }

        dernierDetect = millis();
    }
    else {

        if(millis() - dernierDetect > delaiExtinction){
            eteindreLampadaire();
            noTone(buzzer);
            dejaBip = false;
        }
    }
}

//=========================================================
// Boucle principale
//=========================================================

void loop() {

    long distance = getDistance();

    Serial.print("Distance : ");
    Serial.print(distance);
    Serial.println(" cm");

    switch(MODE){

        case 1:
            modeLampadaire(distance);
            break;

        case 2:
            modeAlarmeIntrusion(distance);
            break;

        case 3:
            modeSirenePermanente(distance);
            break;

        default:
            Serial.println("ERREUR : MODE INVALIDE");
            break;
    }

    delay(80);
}
