# matines

Un réveil matin, fait à la main pour une seule personne. Ce à quoi sert ce
dépôt est dit dans [contexte/INTENTION.md](contexte/INTENTION.md) : c'est le
premier document à lire. Le second est
[contexte/REPRISE.md](contexte/REPRISE.md), qui dit où on en est.

## Où est quoi

```tree
matines/
├── README.md         ce fichier : le plan du dépôt, et lui seul
├── CLAUDE.md         point d'entrée de Claude Code ; il importe, il n'énonce rien
├── LICENSE
├── .gitignore        ce qui n'entre jamais dans le dépôt
├── contexte/         ce qui concerne le projet entier
│   ├── INTENTION.md  à quoi sert matines, ce qui compte comme réussite
│   ├── METHODE.md    comment on écrit, range, travaille
│   ├── GLOSSAIRE.md  un mot, un sens
│   ├── CONTRADICTEUR.md  la consigne de la relecture des briefs et des ADR
│   ├── REPRISE.md    où on en est, par quoi reprendre
│   ├── DECISIONS.md  journal des décisions
│   ├── STOCK.md      ce que l'auteur a déjà
│   ├── adr/          décisions argumentées
│   ├── briefs/       lots de travail
│   └── gabarits/     gabarits d'ADR, de brief et de retour
├── retours/          retours d'exécution des briefs
├── banc/             les essais au banc, hors du réveil
│   └── impulsion/    faire tinter une cloche par électroaimant
├── tools/            la barrière de cohérence
└── .github/          intégration continue
```

Chaque composant — la mécanique, le programme — aura son dossier et son
`CLAUDE.md`, créés par le brief qui le commence.
