# Banc d'essai : l'impulsion

> Ce que l'essai doit établir, comment le monter, et ce qu'on note. Les
> résultats vont au retour de l'essai, dans `retours/`.
>
> **Écrit le : 2026-11-27** — pour les carillons reçus le 1er décembre et les
> électroaimants reçus le 2.

---

## Ce qu'on veut savoir

1. **Une cloche seule réveille-t-elle ?** Sans rien monter.
2. **L'électroaimant fait-il tinter la cloche, et à quelle distance ?**
3. **Avec quels réglages ?** Fréquence, durée d'impulsion, sens de l'aimant.

Chaque réponse change une décision : si la cloche est trop douce, ou si
l'aimant ne la fait pas tinter à 10 mm, la forme du réveil change avant
d'être dessinée.

## Essai 1 — le son seul (1er décembre)

- Faire balancer la boule à la main, doucement puis au maximum, et la laisser
  tinter en continu ; une cloche, puis les deux.
- Écouter depuis le lit, porte de la chambre fermée.
- Mesurer avec une appli sonomètre, téléphone à 1 m ; mesurer de même
  l'alarme du téléphone, pour comparer.

À noter : le niveau des cloches et celui du téléphone, en dB ; l'avis à
l'oreille, depuis le lit.

## Essai 2 — l'électroaimant à la main (2 décembre)

- Mesurer la résistance de l'électroaimant au multimètre : le courant sous
  5 V en découle.
- Coller un aimant de 5 × 1,7 mm sous la boule, à la pâte adhésive.
- Électroaimant face à la boule, à 10 mm ; fermer le circuit à la main, au
  rythme du balancement.
- Recommencer en retournant l'aimant : l'un des sens attire, l'autre repousse.

À noter : la résistance ; si la boule prend de l'amplitude, et dans quel sens
de l'aimant. Au repos, l'aimant est attiré par le noyau de fer : noter si la
boule penche vers l'électroaimant.

## Essai 3 — le programme et le support (2 décembre)

**Matériel** : ESP32, ULN2003, potentiomètre, bouton rotatif, électroaimant,
alimentation 5 V qui tient au moins 1 A, condensateur de 1000 µF ;
[support_bobine.scad](support_bobine.scad) imprimé ;
[impulsion.ino](impulsion.ino) téléversé.

**Câblage**

| De | Vers |
|---|---|
| potentiomètre, curseur | GPIO 34 ; extrémités sur 3,3 V et GND |
| bouton rotatif A, B | GPIO 25, GPIO 26 ; commun sur GND |
| poussoir du bouton rotatif | GPIO 27 et GND |
| GPIO 16, GPIO 17 | ULN2003 IN1, IN2 |
| électroaimant A | entre +5 V et ULN2003 OUT1 |
| électroaimant B, s'il y en a deux | entre +5 V et ULN2003 OUT2 |
| ULN2003 COM | +5 V : ce sont ses diodes de roue libre |
| ULN2003 GND | GND commun avec l'ESP32 |
| condensateur de 1000 µF | entre +5 V et GND, près de l'ULN2003 |

Un canal de l'ULN2003 tient 500 mA. Si la résistance mesurée est sous 10 Ω,
le courant dépasse 500 mA : mettre deux canaux en parallèle par électroaimant,
IN1 avec IN3, et OUT1 avec OUT3.

**Déroulé**

- Électroaimant à 15 mm de la boule, axe à la hauteur de la boule.
- Démarrer, impulsion de 40 ms ; tourner le potentiomètre lentement jusqu'à ce
  que la boule s'emballe. Noter la fréquence.
- À cette fréquence, faire varier la durée d'impulsion : la plus courte qui
  fait tinter.
- Recommencer à 10 mm, puis à 5 mm.
- À la meilleure distance, laisser tinter 60 s et toucher l'électroaimant :
  chauffe-t-il ?

À noter, pour chaque distance : la fréquence, la durée d'impulsion minimale,
le temps avant le premier tintement, la force du son.
