// impulsion.ino — banc d'essai : faire tinter une cloche par impulsions
// magnétiques sur sa boule.
//
// Ce programme d'essai sert à une seule question : à quelle fréquence, avec
// quelle durée d'impulsion et à quelle distance l'électroaimant fait-il
// tinter la cloche ? Il ne fait pas partie du réveil.
//
// Matériel : ESP32, électroaimant HS-P20x15 5 V, ULN2003, potentiomètre,
// bouton rotatif à poussoir. Câblage dans ESSAI.md.
//
// Réglages :
//   potentiomètre       fréquence des impulsions, de 1,5 à 4,0 Hz
//   bouton rotatif      durée de l'impulsion, de 10 à 200 ms, par pas de 5 ms
//   appui court         démarrer, arrêter
//   appui long (> 1 s)  bobine A, bobine B, les deux
// Le moniteur série (115200 bauds) affiche les réglages deux fois par seconde.
// Par sécurité, les bobines s'arrêtent seules au bout de 60 s, et la durée
// d'impulsion ne dépasse jamais la moitié de la période.

const int PIN_POT    = 34;  // entrée analogique seule
const int PIN_ENC_A  = 25;
const int PIN_ENC_B  = 26;
const int PIN_BTN    = 27;  // poussoir du bouton rotatif, vers GND
const int PIN_BOB_A  = 16;  // ULN2003 IN1
const int PIN_BOB_B  = 17;  // ULN2003 IN2

const float FREQ_MIN = 1.5;
const float FREQ_MAX = 4.0;
const int   LARG_MIN = 10;    // ms
const int   LARG_MAX = 200;   // ms
const unsigned long DUREE_MAX = 60000;  // ms de marche continue

int   largeur = 40;           // ms
float frequence = 2.3;        // Hz
bool  enMarche = false;
int   choixBobine = 0;        // 0 : A, 1 : B, 2 : les deux
unsigned long debutMarche = 0;
unsigned long debutPeriode = 0;
bool  bobineActive = false;
unsigned long nbImpulsions = 0;

// Bouton rotatif, lu par sondage : quatre transitions par cran.
int etatEnc = 0;
int pasEnc = 0;
const int8_t TABLE_ENC[16] = {0,-1,1,0, 1,0,0,-1, -1,0,0,1, 0,1,-1,0};

bool btnPrec = HIGH;
unsigned long btnBas = 0;

void couper() {
  digitalWrite(PIN_BOB_A, LOW);
  digitalWrite(PIN_BOB_B, LOW);
  bobineActive = false;
}

void alimenter() {
  digitalWrite(PIN_BOB_A, choixBobine != 1 ? HIGH : LOW);
  digitalWrite(PIN_BOB_B, choixBobine != 0 ? HIGH : LOW);
  bobineActive = true;
}

void lireEncodeur() {
  etatEnc = ((etatEnc << 2) | (digitalRead(PIN_ENC_A) << 1) | digitalRead(PIN_ENC_B)) & 0x0F;
  pasEnc += TABLE_ENC[etatEnc];
  if (pasEnc >= 4 || pasEnc <= -4) {
    largeur += (pasEnc > 0 ? 5 : -5);
    largeur = constrain(largeur, LARG_MIN, LARG_MAX);
    pasEnc = 0;
  }
}

void lireBouton(unsigned long t) {
  bool b = digitalRead(PIN_BTN);
  if (btnPrec == HIGH && b == LOW) btnBas = t;
  if (btnPrec == LOW && b == HIGH && t - btnBas > 30) {   // relâché, anti-rebond
    if (t - btnBas > 1000) {
      choixBobine = (choixBobine + 1) % 3;
    } else {
      enMarche = !enMarche;
      couper();
      if (enMarche) { debutMarche = t; debutPeriode = t; nbImpulsions = 0; }
    }
  }
  btnPrec = b;
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BOB_A, OUTPUT);
  pinMode(PIN_BOB_B, OUTPUT);
  couper();
  pinMode(PIN_ENC_A, INPUT_PULLUP);
  pinMode(PIN_ENC_B, INPUT_PULLUP);
  pinMode(PIN_BTN, INPUT_PULLUP);
  analogReadResolution(12);
  Serial.println("impulsion : appui court pour démarrer");
}

void loop() {
  unsigned long t = millis();
  lireEncodeur();
  lireBouton(t);

  frequence = FREQ_MIN + (FREQ_MAX - FREQ_MIN) * analogRead(PIN_POT) / 4095.0;
  unsigned long periode = (unsigned long)(1000.0 / frequence);
  unsigned long impulsion = min((unsigned long)largeur, periode / 2);

  if (enMarche && t - debutMarche > DUREE_MAX) {
    enMarche = false;
    couper();
    Serial.println("arrêt de sécurité après 60 s");
  }

  if (enMarche) {
    if (t - debutPeriode >= periode) {
      debutPeriode += periode;
      alimenter();
      nbImpulsions++;
    } else if (bobineActive && t - debutPeriode >= impulsion) {
      couper();
    }
  }

  static unsigned long dernierAffichage = 0;
  if (t - dernierAffichage >= 500) {
    dernierAffichage = t;
    const char* noms[] = {"A", "B", "A+B"};
    Serial.printf("%s  f=%.2f Hz  impulsion=%lu ms  bobine=%s  impulsions=%lu\n",
                  enMarche ? "MARCHE" : "arrêt ", frequence, impulsion,
                  noms[choixBobine], nbImpulsions);
  }
}
