/**************************************************************/
// Date de création du programme: 10 septembre 2025
// Date de la dernière modification: 19 septembre 2025
// Nom du programmeur principal: Guillaume Beaulieu
//
// But du programme: solution pour le laboratoire 2-2 simulation
// d'une laveuse avec une matrice de DEL RVB. Le bouton-poussoir
// vert démarre le cycle de lavage, le bouton-poussoir rouge
// arrête (en tout temps) le cycle de lavage. Trois DEL RVB indiquent l'état
// d'avancement du cycle de lavage. L'état de la laveuse est aussi
// affiché sur la matrice de DEL RVB et sur le moniteur série. 
//
// Pour obtenir cet exemple de code, voir le dépôt GitHub suivant :
// https://github.com/gbeaulieuMontmo/243-33A-MO-Labo2_2_Solution.git
/**************************************************************/

#include <Arduino.h>
#include <defines_matrice.h>
#include <bits_manip.h>

#define TEMPS_REMPLISSAGE 5000
#define TEMPS_LAVAGE      8000
#define TEMPS_RINCAGE     6000
#define TEMPS_ESSORAGE    4000
#define TEMPS_FIN_CYCLE   1000
#define TEMPS_CLIGNOTEMENT_ESSORAGE 500
#define TEMPS_CLIGNOTEMENT_LAVAGE 1000

//Définition des couleurs primaires pour plus de lisibilité
//dans le code. Attention, l'ordre est rouge, vert, bleu.
//ici le define contient les trois valeurs car la fonction
//allume_del1, allume_del2 et allume_del3 prend trois
//paramètres.
#define ROUGE 255, 0, 0
#define VERT 0, 255, 0
#define BLEU 0, 0, 255
#define ETEINT 0, 0, 0
#define BLANC 255, 255, 255

//Énumération des états de la machine à états
enum etatMachine {
  ATTENTE,
  REMPLISSAGE,
  LAVAGE,
  RINCAGE,
  ESSORAGE,
  FIN_CYCLE
};

//Création de la variable d'état qui servira à la machine à états
etatMachine etat = ATTENTE;

unsigned long timerEtat = 0; // Pour la gestion du temps sans delay

//Permet d'allumer la DEL 1 de la couleur choisie.
//Param:  rouge = valeur de rouge entre 0 et 255.
//        vert = valeur de vert entre 0 et 255.
//        bleu = valeur de bleu entre 0 et 255.
void allume_del1(int rouge, int vert, int bleu)
{
  analogWrite(DEL1RA, rouge);
  analogWrite(DEL1VA, vert);
  analogWrite(DEL1BA, bleu);
}

//Permet d'allumer la DEL 2 de la couleur choisie.
//Param:  rouge = valeur de rouge entre 0 et 255.
//        vert = valeur de vert entre 0 et 255.
//        bleu = valeur de bleu entre 0 et 255.
void allume_del2(int rouge, int vert, int bleu)
{
  analogWrite(DEL2RA, rouge);
  analogWrite(DEL2VA, vert);
  analogWrite(DEL2BA, bleu);
}

//Permet d'allumer la DEL 3 de la couleur choisie.
//Param:  rouge = valeur de rouge entre 0 et 255.
//        vert = valeur de vert entre 0 et 255.
//        bleu = valeur de bleu entre 0 et 255.
void allume_del3(int rouge, int vert, int bleu)
{
  analogWrite(DEL3RA, rouge);
  analogWrite(DEL3VA, vert);
  analogWrite(DEL3BA, bleu);
}

// Efface l'écran de la matrice de DEL RVB et replace le curseur en (1,1)
void effaceEcran() {
  matrix.fillScreen(matrix.Color333(0, 0, 0));
  matrix.setCursor(1, 1);
}

// Fonction pour l'état ATTENTE
void etatAttente() {
  matrix.setCursor(1, 1);
  matrix.print("Arret");
  Serial.println("Arrêt");

  // Éteint toutes les DEL RVB
  allume_del1(ETEINT);
  allume_del2(ETEINT);
  allume_del3(ETEINT);

  if (bitRead(PINC, BTN_A) == LOW) {
    delay(50); // Anti-rebond rapide, peut être remplacé par une gestion plus avancée
    if (bitRead(PINC, BTN_A) == LOW) {
      effaceEcran();
      etat = REMPLISSAGE;
      timerEtat = millis();
    }
  }
}

void etatRemplissage() {
  matrix.setCursor(1, 1);
  matrix.print("REMP.");
  Serial.println("REMPLISSAGE");

  // Allume la DEL1 en vert
  allume_del1(VERT);
  allume_del2(ETEINT);
  allume_del3(ETEINT);

  if (bitRead(PINC, BTN_B) == LOW) {
    delay(50);
    if (bitRead(PINC, BTN_B) == LOW) {
      effaceEcran();
      etat = ATTENTE;
    }
  } else if (millis() - timerEtat >= TEMPS_REMPLISSAGE) {
    effaceEcran();
    etat = LAVAGE;
    timerEtat = millis();
  }
}

void etatLavage() {
  matrix.setCursor(1, 1);
  matrix.print("LAVAGE");
  Serial.println("LAVAGE");

  allume_del1(ETEINT);
  allume_del3(ETEINT);

  //Faire clignoter la DEL2 en bleu
  //Ici on utilise le fait que la division entière
  //de millis() par TEMPS_CLIGNOTEMENT_LAVAGE
  //change de valeur toutes les TEMPS_CLIGNOTEMENT_LAVAGE
  //millisecondes. En utilisant le modulo 2, on
  //obtient une valeur qui alterne entre 0 et 1.
  //Ici la DEL2 sera allumée pendant TEMPS_CLIGNOTEMENT_LAVAGE
  //millisecondes et éteinte pendant TEMPS_CLIGNOTEMENT_LAVAGE
  //millisecondes.
  if ((millis() / TEMPS_CLIGNOTEMENT_LAVAGE) % 2 == 0) {
    allume_del2(BLEU);
  } else {
    allume_del2(ETEINT);
  }

  if (bitRead(PINC, BTN_B) == LOW) {
    delay(50);
    if (bitRead(PINC, BTN_B) == LOW) {
      effaceEcran();
      etat = ATTENTE;
    }
  } else if (millis() - timerEtat >= TEMPS_LAVAGE) {
    effaceEcran();
    etat = RINCAGE;
    timerEtat = millis();
  }
}

void etatRincage() {
  matrix.setCursor(1, 1);
  matrix.print("RINCAGE");
  Serial.println("RINCAGE");

  //Allume la DEL3 en vert
  allume_del1(ETEINT);
  allume_del2(ETEINT);
  allume_del3(BLEU);

  if (bitRead(PINC, BTN_B) == LOW) {
    delay(50);
    if (bitRead(PINC, BTN_B) == LOW) {
      effaceEcran();
      etat = ATTENTE;
    }
  } else if (millis() - timerEtat >= TEMPS_RINCAGE) {
    effaceEcran();
    etat = ESSORAGE;
    timerEtat = millis();
  }
}

void etatEssorage() {
  matrix.setCursor(1, 1);
  matrix.print("ESSORAGE");
  Serial.println("ESSORAGE");

  allume_del1(ETEINT);
  allume_del2(ETEINT);

  //Faire clignoter la DEL3 en rouge
  if ((millis() / TEMPS_CLIGNOTEMENT_ESSORAGE) % 2 == 0) {
    allume_del3(ROUGE);
  } else {
    allume_del3(ETEINT);
  }

  if (bitRead(PINC, BTN_B) == LOW) {
    delay(50);
    if (bitRead(PINC, BTN_B) == LOW) {
      effaceEcran();
      etat = ATTENTE;
    }
  } else if (millis() - timerEtat >= TEMPS_ESSORAGE) {
    effaceEcran();
    etat = FIN_CYCLE;
    timerEtat = millis();
  }
}

void etatFinCycle() {
  matrix.setCursor(1, 1);
  matrix.print("FIN CYCLE");
  Serial.println("FIN CYCLE");

  allume_del1(ETEINT);
  allume_del2(ETEINT);
  allume_del3(ETEINT);

  if (millis() - timerEtat >= TEMPS_FIN_CYCLE) {
    effaceEcran();
    etat = ATTENTE;
  }
}

void setup() {
  Serial.begin(9600);
  matrix.begin();
  matrix.fillScreen(matrix.Color888(ETEINT));
  matrix.setTextColor(matrix.Color888(BLANC));
  matrix.setTextSize(1);

  DDRG = setBitM(DDRG, B00000111); // Configure les broches de la DEL1 RVB comme sorties
  DDRL = setBitM(DDRL, B11111100); // Configure les broches de la DEL2 et DEL3 RVB comme sorties
  DDRC = clearBitM(DDRC, B11111110); // Configure les broches des boutons-poussoirs comme entrées
  PORTC = setBitM(PORTC, B11111110); // Active les résistances de pullups des broches des boutons-poussoirs
  etat = ATTENTE;
}

void loop() {
  switch (etat)
  {
    case ATTENTE:
      etatAttente();
      break;
    case REMPLISSAGE:
      etatRemplissage();
      break;
    case LAVAGE:
      etatLavage();
      break;
    case RINCAGE:
      etatRincage();
      break;
    case ESSORAGE:
      etatEssorage();
      break;
    case FIN_CYCLE:
      etatFinCycle();
      break;
  }
}
