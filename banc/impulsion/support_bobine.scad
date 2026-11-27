// support_bobine.scad — banc d'essai : tient l'électroaimant HS-P20x15 face
// à la boule d'une cloche, à distance et à hauteur réglables.
//
// Deux pièces, imprimées à plat sans support :
//   le rail     une plaque avec une fente et des repères tous les 5 mm ;
//   le chariot  une équerre qui coulisse sur le rail ; l'électroaimant se visse
//               au dos par son taraudage M3, dans une fente verticale.
// Vis : une M3 × 12 pour la coulisse (tête sous le rail, écrou sur le pied),
// une M3 × 8 pour l'électroaimant.
// Choisir la pièce à exporter avec `piece` : "rail", "chariot" ou "les_deux".

piece = "les_deux";

// Électroaimant HS-P20x15 : Ø 20, hauteur 15, taraudage M3 au centre du dos.
bob_d = 20;
bob_h = 15;

m3   = 3.4;    // passage de vis M3
tete_d = 6.2;  // tête de vis M3, avec jeu
tete_h = 3.2;
jeu  = 0.3;

// Rail
rail_l = 120;
rail_w = 30;
rail_e = 5;
fente_debut = 15;
fente_fin   = 105;

// Chariot
pied_l = 26;
pied_w = rail_w;
pied_e = 4;
mur_e  = 4;
mur_h  = 55;
fente_v_bas  = 12;  // hauteur mini de l'axe de la bobine
fente_v_haut = 45;  // hauteur maxi
renfort = 3;

$fn = 48;

module fente(longueur, largeur, epaisseur) {
    hull() {
        cylinder(d = largeur, h = epaisseur);
        translate([longueur, 0, 0]) cylinder(d = largeur, h = epaisseur);
    }
}

module rail() {
    difference() {
        cube([rail_l, rail_w, rail_e]);
        // fente de coulisse
        translate([fente_debut, rail_w / 2, -1])
            fente(fente_fin - fente_debut, m3, rail_e + 2);
        // dessous : rainure où coulisse la tête de la vis, pour que le rail
        // reste à plat sur la table
        translate([fente_debut, rail_w / 2, -0.01])
            fente(fente_fin - fente_debut, tete_d, tete_h);
        // repères tous les 5 mm le long d'un bord, plus longs tous les 10 mm
        for (x = [fente_debut : 5 : fente_fin]) {
            long = (round((x - fente_debut) / 5) % 2 == 0) ? 6 : 3;
            translate([x - 0.4, -0.01, rail_e - 0.6])
                cube([0.8, long, 0.61]);
        }
    }
}

module chariot() {
    difference() {
        union() {
            // pied
            cube([pied_l, pied_w, pied_e]);
            // mur vertical, à l'avant du pied : la bobine se fixe sur sa face avant
            cube([mur_e, pied_w, mur_h]);
            // deux renforts triangulaires
            for (y = [0, pied_w - renfort])
                translate([0, y, 0])
                    rotate([90, 0, 0]) translate([0, 0, -renfort])
                        linear_extrude(renfort)
                            polygon([[0, 0], [pied_l, 0], [0, mur_h * 0.6]]);
        }
        // passage de la vis de coulisse, dans l'axe de la fente du rail
        translate([pied_l * 0.6, pied_w / 2, -1]) cylinder(d = m3, h = pied_e + 2);
        // fente verticale pour la vis M3 de la bobine
        translate([-1, pied_w / 2, fente_v_bas])
            rotate([0, 90, 0]) rotate([0, 0, 180])
                fente(fente_v_haut - fente_v_bas, m3, mur_e + 2);
    }
}

// Repère visuel seulement : l'électroaimant en place, axe à 25 mm.
module bobine_fantome(hauteur_axe = 25) {
    %translate([-bob_h, pied_w / 2, hauteur_axe])
        rotate([0, 90, 0]) cylinder(d = bob_d, h = bob_h);
}

if (piece == "rail") rail();
if (piece == "chariot") chariot();
if (piece == "les_deux") {
    rail();
    translate([0, rail_w + 10, 0]) { chariot(); bobine_fantome(); }
}
