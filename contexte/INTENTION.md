# INTENTION.md — Pourquoi matines existe

> **À lire avant tout arbitrage de conception.** Ce document dit à quoi sert
> matines et ce qui compte comme réussite. Les ADR, les briefs et les critères
> d'acceptation se vérifient contre lui : une décision techniquement défendable
> mais contraire à l'intention est une mauvaise décision.
>
> Rédigé le 2026-11-26, à la création du dépôt, à partir de ce que l'auteur a
> dit du projet. Ses points ouverts ont été tranchés par l'auteur le même jour —
> [journal](DECISIONS.md), 2026-11-26.

---

## Le point de départ

Le réveil de la destinataire est tombé en panne. Elle l'a dit elle-même : on
peut en racheter un, ce n'est pas cher. L'auteur préfère en faire un.

matines n'existe donc pas parce qu'il manque un réveil dans le commerce, mais
parce qu'un objet fait à la main, pour une personne, vaut mieux qu'un objet
acheté. Ce qui justifie le projet est ce qui le distingue d'un réveil à quinze
euros ; ce qui le menace est d'être moins fiable que lui.

---

## Ce que matines est

**Un réveil matin, fait par l'auteur pour sa femme.** Un seul exemplaire. Il
vit chez l'auteur : il peut être repris, réparé, amélioré.

Il doit être prêt pour Noël 2026. Il réveille, et il dit la température de la
pièce ; il ne fait rien d'autre.

## 1. Un bel objet, original

Ce qui le distingue d'un réveil du commerce, c'est sa forme et sa matière, ou
une idée qu'on ne trouve pas en magasin. Il a sa place dans une chambre, et il
fait plaisir à voir.

**Ce sont deux carillons de porte, dos à dos** : deux supports en C, en bois,
d'où pend une boule au-dessus d'une cloche en laiton, adossés à un bloc central
qui abrite l'électronique. Rien ne pousse la boule comme le fait une porte :
une force cachée la met en mouvement, et elle frappe la cloche. Le nom du projet
en vient : les cloches sonnent matines.

**Il réveille par l'aube, puis par les cloches.** Le bloc et l'intérieur des
cloches s'éclairent lentement avant l'heure du réveil ; les cloches sonnent à
l'heure du réveil.

## 2. Simple et ergonomique

**Elle s'en sert sans notice.** Régler l'heure du réveil, l'activer, le
désactiver, l'arrêter le matin, et repousser la sonnerie si elle le veut : des
gestes évidents, faisables dans le noir et à moitié endormie.

**Un réveil qui ne sonne pas est pire qu'un réveil absent.** Elle compte dessus
pour se lever. Ce qui l'empêcherait de sonner à l'heure dite — coupure de
courant, heure perdue, réglage ambigu — est le premier risque à traiter, et un
état douteux se voit.

**Il ne gêne pas la nuit** : ni lumière qui empêche de dormir, ni bruit en
dehors de la sonnerie.

**Les gestes** — chacun le sien, pour qu'on ne les confonde pas dans le noir :

| Geste | Comment |
|---|---|
| Arrêter | poser la main sur une cloche ; l'aube et les cloches se taisent |
| Repousser | taper sur le dessus du bloc |
| Régler l'heure du réveil | tourner le bouton rotatif, appuyer pour valider |
| Armer, désarmer | basculer le levier, dont la position se sent au doigt |

**Ce qu'il affiche** : rien, la nuit. Quand on touche la façade, l'heure et
l'état armé apparaissent quelques secondes, à travers la matière, et leur
couleur dit la température de la pièce. Une heure perdue fait luire faiblement
le bloc : l'état douteux se voit.

**Il s'alimente sur le secteur, avec un accu de secours** qui garde l'heure et
le laisse sonner pendant une coupure.

## 3. Fait de ce que l'auteur a déjà

**Les composants viennent d'abord du stock de l'auteur** —
[STOCK.md](STOCK.md). Une pièce s'achète quand le stock n'a rien qui convienne,
et on dit pourquoi. Les pièces de structure sont imprimées.

---

## Ce qui compte comme réussite

| | |
|---|---|
| ✅ | Elle s'en sert dès le premier soir, sans qu'on lui explique deux fois |
| ✅ | Il sonne chaque matin à l'heure réglée, coupure de courant comprise |
| ✅ | Elle le trouve beau, et quelqu'un demande d'où il vient |
| ✅ | Il est fait, pour l'essentiel, de pièces que l'auteur avait déjà |

## Ce qui compte comme échec

| | |
|---|---|
| ❌ | Un matin sans sonnerie, sans que rien ne l'ait annoncé |
| ❌ | Un geste qu'il faut réapprendre, ou qu'on rate dans le noir |
| ❌ | Une lumière ou un bruit qui gêne la nuit |
| ❌ | Un objet qu'elle remplace par un réveil du commerce |

---

## Hors périmètre

**La série.** Un exemplaire, pour une personne.

**La vente**, et tout ce qu'elle imposerait.

**Le réseau.** Un réveil qui dépend d'un réseau peut se taire le jour où il
manque ; celui-ci garde l'heure seul.

**Toute autre fonction** que réveiller et dire la température, pour Noël. Une idée en plus pourra venir ensuite,
puisqu'il vit chez l'auteur.
