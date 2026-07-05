
#  **README – Projet Multimode Lampadaire / Alarme / Sirène (Arduino Uno)**

##  **Description générale du projet**
Ce projet implémente un système multifonction basé sur un **Arduino Uno**, capable de fonctionner selon trois modes distincts :

1. **Lampadaire intelligent**  
   Détection de présence → allumage des LED → double bip → extinction automatique.

2. **Alarme anti‑intrusion**  
   Détection → clignotement LED + sirène type police tant que l’obstacle est présent.

3. **Sirène permanente**  
   Une seule détection → sirène infinie → arrêt uniquement par RESET ou coupure d’alimentation.

La sélection du mode se fait par la directive :

```cpp
#define MODE 1   // ou 2 ou 3
```

---

#  **Matériel utilisé**

- Arduino Uno R3  
- Capteur ultrason **HC‑SR04**  
- 3 LED (blanche, bleue, verte)  
- 3 résistances 220 Ω  
- Buzzer piézo 5V  
- Câbles Dupont  
- Breadboard  

---

#  **Branchements complets**

##  **1. LED (avec résistances 220 Ω)**

| Couleur LED | Broche Arduino | Résistance | Type |
|-------------|----------------|------------|------|
| Blanche     | D8             | 220 Ω      | OUTPUT |
| Bleue       | D13            | 220 Ω      | OUTPUT |
| Verte       | D11            | 220 Ω      | OUTPUT |

### Schéma textuel
```
Arduino D8  ----[220Ω]----|>|---- GND   (LED blanche)
Arduino D13 ----[220Ω]----|>|---- GND   (LED bleue)
Arduino D11 ----[220Ω]----|>|---- GND   (LED verte)
```

---

##  **2. Buzzer**

| Élément | Broche Arduino |
|---------|----------------|
| Buzzer + | D4 |
| Buzzer – | GND |

### Schéma textuel
```
Arduino D4 ---- (+ Buzzer)
Arduino GND --- (- Buzzer)
```

---

##  **3. Capteur ultrason HC‑SR04**

| Broche HC‑SR04 | Broche Arduino |
|----------------|----------------|
| VCC            | 5V |
| GND            | GND |
| TRIG           | D6 |
| ECHO           | D7 |

### Schéma textuel
```
HC-SR04 VCC  ---- 5V
HC-SR04 GND  ---- GND
HC-SR04 TRIG ---- D6
HC-SR04 ECHO ---- D7
```

---

#  **Fonctionnement des modes**

##  **MODE 1 : Lampadaire intelligent**
- Détection < 100 cm → allumage des LED  
- Double bip (une seule fois)  
- Extinction automatique après 1 seconde sans détection  
- Affichage série de la distance

### Utilisation typique
Lampadaire extérieur, couloir, éclairage automatique.

---

##  **MODE 2 : Alarme anti‑intrusion**
- Détection < 100 cm →  
  - LED clignotantes  
  - Sirène type police (montée/descente de fréquence)  
- Arrêt immédiat dès que l’obstacle disparaît

### Utilisation typique
Sécurisation de pièce, détecteur de passage.

---

##  **MODE 3 : Sirène permanente**
- Une seule détection < 100 cm → sirène infinie  
- Ne s’arrête que par :
  - RESET Arduino  
  - Coupure d’alimentation  

### Utilisation typique
Système d’alarme dissuasif.

---

#  **Affichage série**
Le moniteur série affiche en continu :

```
=== SYSTEME MULTIMODE ARDUINO ===
Mode actif : X
Distance : 87 cm
```

Permet de vérifier la détection et le comportement du système.

---

#  **Structure du code**
Le programme est organisé en sections :

- En‑tête professionnel  
- Déclaration des broches  
- Variables globales  
- Setup()  
- Fonctions :
  - Mesure ultrason stabilisée  
  - Gestion LED  
  - Double bip  
  - Sirène police  
  - Mode 1  
  - Mode 2  
  - Mode 3  
- Loop() avec switch(MODE)

---

#  **Schéma global du montage (ASCII)**

```
                +----------------------+
                |      Arduino Uno     |
                |                      |
                | D8  ---- LED Blanche |
                | D13 ---- LED Bleue   |
                | D11 ---- LED Verte   |
                | D4  ---- Buzzer +    |
                | GND ---- Buzzer -    |
                | D6  ---- TRIG HC-SR04|
                | D7  ---- ECHO HC-SR04|
                | 5V  ---- VCC HC-SR04 |
                | GND ---- GND HC-SR04 |
                +----------------------+
```

---

#  **Installation et utilisation**

1. Brancher tous les composants selon le schéma ci‑dessus.  
2. Charger le fichier `Projet_Multimode_Lampadaire_Alarme_Sirene.ino`.  
3. Choisir le mode dans le code :

```cpp
#define MODE 1
```

4. Ouvrir le moniteur série (9600 baud).  
5. Tester la détection en approchant un objet du capteur.

