#ifndef QR_CODE_GENERATION_UTILITAIRES_H
#define QR_CODE_GENERATION_UTILITAIRES_H

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>
#include <assert.h>
#include <windows.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>

#define BLANC al_map_rgb(255, 255, 255)
#define NOIR al_map_rgb(0, 0, 0)
#define ROUGE al_map_rgb(255, 0, 0)
#define VERT al_map_rgb(0, 255, 0)
#define BLEU al_map_rgb(0, 0, 255)
#define JAUNE al_map_rgb(255, 255, 0)
#define VIOLET al_map_rgb(255, 0, 255)

#define LARGEUR_FENETRE 1280
#define HAUTEUR_FENETRE 720
#define FPS 60.0

enum NiveauDeCorrection {
    Low = 1,
    Medium = 2,
    Quartile = 3,
    High = 4
};

enum DataMode {
    numeric = 1,
    alphanumeric = 2,
    _byte = 3,
    kanji = 4
};

enum CouleurPixel {
    blanc = 0,
    noir = 1,
    rouge = 2,
    vert = 3,
    bleu = 4,
    jaune = 5,
    violet = 6
};

enum MaskPattern {
    mask_1 = 1,
    mask_2 = 2,
    mask_3 = 3,
    mask_4 = 4,
    mask_5 = 5,
    mask_6 = 6,
    mask_7 = 7,
    mask_8 = 8
};

typedef struct {
    ALLEGRO_DISPLAY *display;
    ALLEGRO_EVENT_QUEUE *event_queue;
    ALLEGRO_TIMER *timer;
    ALLEGRO_FONT *font;
} Allegro;

// Pixel
#define TAILLE_PIXEL floor(HAUTEUR_FENETRE / code.taille)

typedef struct {
    enum CouleurPixel couleur;
} Pixel;

// Code
#define NOMBRE_MAX_CARACTERES 250
#define NIVEAU_DE_CORRECTION Low
#define MASK_PATTERN mask_4

typedef struct {
    char donnees[NOMBRE_MAX_CARACTERES];
    int nombre_caracteres, version, taille, nombre_pixels, pourcentage_de_correction, nombre_alignement_patterns;
    enum NiveauDeCorrection niveau_de_correction;
    enum DataMode data_mode;
    enum MaskPattern mask_pattern;
    Pixel *pixels;
    int donnees_binaires[8 * NOMBRE_MAX_CARACTERES];
    int nombre_caracteres_binaires[9];
    int BCH_binaires[10];
    int total_donnes[8 * NOMBRE_MAX_CARACTERES + 4]; // données binaires + 4 zeros + patterns qui se repete
} Code;

#endif
