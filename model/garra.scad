// =====================================================================
// OrbitalFire - Garra de coleta de amostras (v2 - refinada)
// PBML - Project-Based Maker Lab | FIAP Global Solution 2026
//
// Garra de 2 dedos curvos e afilados (estilo talao), acionada por servo
// 9g (SG90), para captura de amostras em microgravidade. Parametrica.
// =====================================================================

// -------------------- PARAMETROS (ajuste aqui) --------------------
abertura_garra   = 34;   // vao entre as bases dos dedos (mm)
comprimento_dedo = 46;   // comprimento de cada dedo (mm)
r_dedo_base      = 5.0;  // raio do dedo na base (mm)
r_dedo_ponta     = 2.0;  // raio do dedo na ponta (afilamento) (mm)
prof_dedo        = 12;   // "largura" do dedo no eixo Y (mm)
curvatura        = 70;   // quanto o dedo curva para dentro (graus)

base_larg = 56;          // largura da base (mm)
base_prof = 40;          // profundidade da base (mm)
base_alt  = 8;           // altura da base (mm)

// Encaixe do micro servo 9g (SG90)
servo_x = 23.2; servo_y = 12.8; servo_z = 23;

// Frisos de preensao na face interna da ponta
n_frisos = 4; friso_r = 1.0;

$fn = 56;

// -------------------- AUXILIARES --------------------
function pos(t, curl) = [ -curl * (1 - cos(t * curvatura)), 0, t * comprimento_dedo ];
function raio(t) = r_dedo_base * (1 - t) + r_dedo_ponta * t;

module no(r, prof) {
    hull() {
        translate([0, -prof/2 + r, 0]) sphere(r);
        translate([0,  prof/2 - r, 0]) sphere(r);
    }
}

module no_em(i, passos, curl) {
    t = i / passos;
    translate(pos(t, curl)) no(raio(t), prof_dedo);
}

module dedo() {
    passos = 22;
    curl = (abertura_garra/2 - 2) / (1 - cos(curvatura));
    union() {
        for (i = [0 : passos - 1])
            hull() { no_em(i, passos, curl); no_em(i + 1, passos, curl); }
        for (k = [1 : n_frisos]) {
            tt = 0.62 + k * (0.30 / (n_frisos + 1));
            translate(pos(tt, curl) - [raio(tt) - friso_r*0.3, 0, 0])
                no(friso_r, prof_dedo * 0.7);
        }
    }
}

module base() {
    difference() {
        union() {
            hull() for (x = [-base_larg/2 + 6, base_larg/2 - 6])
                   for (y = [-base_prof/2 + 6, base_prof/2 - 6])
                       translate([x, y, 0]) cylinder(h = base_alt, r = 6);
            translate([0, 0, base_alt])
                hull() for (x = [-base_larg/2 + 12, base_larg/2 - 12])
                       for (y = [-base_prof/2 + 9, base_prof/2 - 9])
                           translate([x, y, 0]) cylinder(h = 3, r = 5);
            translate([0, 0, base_alt]) difference() {
                cylinder(h = 5, r = servo_x/2 + 5);
                translate([0,0,-1]) cylinder(h = 7, r = servo_x/2 + 2);
            }
        }
        translate([-servo_x/2, -servo_y/2, -1]) cube([servo_x, servo_y, base_alt + 12]);
        for (x = [-base_larg/2 + 7, base_larg/2 - 7])
            for (y = [-base_prof/2 + 7, base_prof/2 - 7])
                translate([x, y, -1]) cylinder(h = base_alt + 2, r = 1.7);
    }
}

module garra_completa() {
    base();
    translate([abertura_garra/2, 0, base_alt]) dedo();
    mirror([1, 0, 0]) translate([abertura_garra/2, 0, base_alt]) dedo();
}

garra_completa();
