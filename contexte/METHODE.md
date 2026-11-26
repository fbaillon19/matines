# METHODE.md — Comment on travaille dans matines

> Les règles qui valent pour tout le dépôt. Les règles techniques propres à un
> composant sont dans son `CLAUDE.md`.
>
> Reprises de la méthode de mamoon le 2026-11-26, adaptées à un objet unique
> qui vit chez l'auteur. Les deux méthodes évoluent désormais séparément.

---

## 1. Une information n'est écrite qu'à un seul endroit

**Non négociable.** Une information — un fait, un chiffre, une date, une règle,
une liste, un raisonnement — a **un** document propriétaire. Partout ailleurs, on
y renvoie par un lien.

- **Un renvoi dit où, pas quoi.** « Voir l'ADR-0001 », avec son lien, et non
  une reformulation suivie du lien : une paraphrase est une copie, et elle
  divergera comme une copie.
- **Un identifiant n'est pas une information, c'est une adresse.** Citer
  `ADR-0001` ou `D4` est libre ; avec un lien quand le document existe.
- **Les documents en ajout seul sont des archives datées** — journal des
  décisions, ADR acceptés, briefs clos, retours. Ce qu'ils disent vaut à leur
  date ; une règle en vigueur vit dans un document vivant, et l'archive y
  renvoie.
- **Quand on trouve un doublon**, on désigne le propriétaire, on supprime
  l'autre occurrence et on la remplace par un lien. On ne synchronise jamais deux
  copies.

La barrière de cohérence (`tools/coherence.py`) signale les doublons et les
liens cassés.

## 2. Où ranger

| Ce qui concerne | Va dans |
|---|---|
| Le projet entier | `contexte/` |
| Un seul composant | le dossier du composant, créé par le brief qui le commence |
| Le retour d'exécution d'un brief | `retours/` |
| Ce que l'auteur a en stock | [STOCK.md](STOCK.md) |
| Un fichier dont Git ne sait pas lire les différences (modèle 3D, photo, fiche technique en PDF) | hors du dépôt, dans le dossier `Projets-Frederic/Matines` du Google Drive de l'auteur : `impression/`, les pièces imprimées du réveil dans leur dernière version et les fichiers du trancheur ; `assemblage/`, les mêmes pièces et les encombrements, pour la vue 3D ; `essais/`, les pièces d'essai, qui ne vont pas dans le réveil ; `stock/`, les photos et fiches techniques des pièces du stock. Les sources OpenSCAD, qui sont du texte, entrent au dépôt |

Le plan du dépôt est dans le [README](../README.md).

**On jette ce qui ne sert plus.** Un document dont l'objet a disparu se
supprime ; il ne s'archive pas. Git garde ce qu'il faut garder.

## 3. Qui fait quoi

| | Cowork | Claude Code | L'auteur |
|---|---|---|---|
| Rôle | Analyse, décisions, spécifications | Implémentation, tests, intégration continue | Arbitre ; matériel ; dépôts distants |
| Écrit | les `.md`, hors `retours/` | le code, les tests, les outils, la CI, `retours/` | — |
| Git | ses commits, **avant chaque travail confié à Claude Code** ; il ne pousse jamais | ses commits | pousse ; et tout ce qui touche au dépôt distant |

**La frontière est le type de fichier, pas la nature du contenu.** Un fichier
sans propriétaire n'est tenu par personne.

**L'exécutant d'un brief n'écrit rien dans `contexte/`** : ni le bilan ni la
clôture du brief, ni `REPRISE.md`, ni le journal. Ce qu'il voudrait y voir
changer va à son retour, dans « Questions laissées » ; Cowork coche la
clôture et écrit le bilan.

**Rien ne reste dans une conversation.** Cowork transmet par un **brief**
(`contexte/briefs/`, gabarit [brief](gabarits/brief.md)) ; l'exécutant répond par
un **retour** (`retours/NNNN-retour-sujet.md`, gabarit [retour](gabarits/retour.md)),
qui porte, pour chaque critère, la commande, l'instrument et la sortie. Un
résultat annoncé en conversation et absent du retour n'existe pas.

**Tout brief passe une relecture contradictoire avant de partir.** Une fois le
brief écrit, Cowork lance le contradicteur, un agent qui n'a pas vu sa
rédaction, avec la consigne [CONTRADICTEUR.md](CONTRADICTEUR.md). Le
contradicteur lit et ne modifie rien. Cowork traite chaque point — corrigé, ou
écarté avec sa raison —, le consigne dans la section « Relecture
contradictoire » du brief, et soumet à l'auteur ce qui relève de lui. Le brief
n'est commité, et confié, qu'ensuite.

**Une décision d'architecture** passe par un ADR ([gabarit](gabarits/adr.md)),
confronté à [INTENTION.md](INTENTION.md) et relu par le contradicteur avant
d'être accepté, puis consigné dans [DECISIONS.md](DECISIONS.md).

## 4. Sécurité et vie privée

**Aucun identifiant, aucune adresse locale, aucun SSID dans un fichier
versionné** — ni en commentaire, ni à titre d'exemple.

**Aucune donnée sur la destinataire dans le dépôt** : ni nom, ni habitude, ni
heure de lever. On écrit « la destinataire ». Le dépôt peut un jour devenir
public ; elle n'y a pas consenti.

## 5. Commits

Format `type: sujet` — `feat`, `fix`, `refactor`, `docs`, `test`, `build`, `ci`,
`security`. Un commit, un changement cohérent. Citer l'identifiant quand il
existe : `fix: … (ADR-0001, D4)`.

## 6. Réflexes

- **Partir du stock.** Avant de choisir une pièce, regarder
  [STOCK.md](STOCK.md) ; une pièce achetée se justifie.
- **Valider sur le réel.** Une compilation ne prouve rien sur une cible
  embarquée ; un test alimenté par des entrées inventées non plus. Une
  sonnerie se vérifie en la laissant sonner, une coupure en coupant.
- **Le réveil arrive vérifié, ou n'arrive pas.** Il tourne au banc plusieurs
  nuits avant de rejoindre la chambre ; la vérification se consigne.
- **Ne pas élargir le périmètre.** Un défaut trouvé en chemin se signale ; il ne
  se corrige pas dans la foulée.
- **Un commentaire n'est pas une preuve.** Vérifier le code ; en modifiant un
  bloc, corriger son commentaire.
- **En cas de doute sur un arbitrage, s'arrêter et demander.**

## 7. Développer module par module

- **Un module se teste isolément** : il se compile et s'exécute sans les autres,
  sur l'hôte quand il est de logique pure, sur un banc minimal quand il touche
  au matériel. Ce dont il dépend lui est fourni par une interface, qu'un test
  remplace.
- **On n'agrège que ce dont le comportement est certain.** Un module rejoint
  l'ensemble quand ses tests passent et que son comportement réel a été
  constaté ; l'assemblage se vérifie ensuite pour lui-même, en ajoutant un
  module à la fois.
- **Au banc d'un brief, on ne teste que ce qui valide le projet.** Un essai
  part de la fonction du composant dans le réveil, et de rien d'autre. Un essai
  qui ne changerait aucune décision ne se fait pas.
- **Une bonne couverture, sans excès.** On teste ce qui peut être faux sans se
  voir : les règles, les bornes, les pannes et les reprises. On ne teste ni
  l'évidence, ni la bibliothèque d'un tiers, ni un détail d'implémentation
  qu'un remaniement légitime ferait échouer.

## 8. Un mot, un sens

**Le vocabulaire a un propriétaire : [GLOSSAIRE.md](GLOSSAIRE.md).**

- **Un terme du glossaire s'emploie dans son sens, et lui seul** — dans les
  documents, les briefs, les retours, les messages de commit et les échanges.
  Un mot que le glossaire écarte ne s'emploie pas.
- **Un terme nouveau, ou trouvé employé en deux sens, entre au glossaire dans le
  commit qui l'introduit ou le corrige.** Cowork le tient. Claude Code n'écrit
  pas le glossaire : il signale dans son retour, sous « Trouvé en chemin », un
  terme absent ou ambigu.
- **Le code garde ses identifiants anglais** ; quand ils diffèrent du mot
  français, le glossaire donne la correspondance.
- **En reprenant une session**, on lit le glossaire avec la méthode ; un écart
  trouvé dans un document vivant se corrige en place.
