#include "Data.h"

void placement_finder_patterns(Code *code, int decalage) {
    for (int i = 0; i < 7; i++) {
        code->pixels[i + decalage].couleur = noir;
    }

    code->pixels[code->taille + decalage].couleur = noir;
    for (int i = 1; i < 6; i++) {
        code->pixels[code->taille + i + decalage].couleur = blanc;
    }
    code->pixels[code->taille + 6 + decalage].couleur = noir;

    for (int j = 2; j < 5; j++) {
        code->pixels[j * code->taille + decalage].couleur = noir;
        code->pixels[j * code->taille + 1 + decalage].couleur = blanc;

        for (int i = 2; i < 5; i++) {
            code->pixels[j * code->taille + i + decalage].couleur = noir;
        }

        code->pixels[j * code->taille + 5 + decalage].couleur = blanc;
        code->pixels[j * code->taille + 6 + decalage].couleur = noir;
    }

    code->pixels[5 * code->taille + decalage].couleur = noir;
    for (int i = 1; i < 6; i++) {
        code->pixels[5 * code->taille + i + decalage].couleur = blanc;
    }
    code->pixels[5 * code->taille + 6 + decalage].couleur = noir;

    for (int i = 0; i < 7; i++) {
        code->pixels[6 * code->taille + i + decalage].couleur = noir;
    }
}

void placement_white_separator(Code *code, int decalage_1_v, int decalage_2_v, int decalage_1_h, int decalage_2_h) {
    // Vertical
    for (int i = 0; i < 7; i++) {
        code->pixels[((i + decalage_1_v) * code->taille) + decalage_2_v].couleur = jaune;
    }

    // Horizontal
    for (int i = 0; i < 8; i++) {
        code->pixels[(decalage_1_h * code->taille) + i + decalage_2_h].couleur = jaune;
    }
}

void dessiner_alignement_patterns(Code *code, int centre) {
    // on dessiner les elements en inverse pour pouvoir dessiner avec des boucles for

    // Deuxieme couche
    for (int j = -2; j <= 2; j++) {
        for (int i = -2; i <= 2; i++) {
            code->pixels[centre - code->taille * j + i].couleur = noir;
        }
    }

    // Première couche
    for (int j = -1; j <= 1; j++) {
        for (int i = -1; i <= 1; i++) {
            code->pixels[centre - code->taille * j + i].couleur = blanc;
        }
    }

    // Centre
    code->pixels[centre].couleur = noir;
}

void placement_alignement_patterns(Code *code, int nombre_alignement_patterns) {
    switch (nombre_alignement_patterns) {
        case 1:
            // on dessine un alignement pattern décalé de 4 pixel du bord de droite et du bas
            dessiner_alignement_patterns(code, (code->taille - 7) * code->taille + code->taille - 7);
            break;
        case 6:
            dessiner_alignement_patterns(code, (code->taille - 7) * code->taille + code->taille - 7);
            break;
        case 13:
            dessiner_alignement_patterns(code, (code->taille - 7) * code->taille + code->taille - 7);
            break;
        case 22:
            dessiner_alignement_patterns(code, (code->taille - 7) * code->taille + code->taille - 7);
            break;
        case 46:
            dessiner_alignement_patterns(code, (code->taille - 7) * code->taille + code->taille - 7);
            break;
        default:
            printf("Nombre d'alignement patterns non supporté\n");
            break;
    }
}

void placement_timing_patterns(Code *code) {
    for (int i = 8; i < code->taille - 8; i++) {
        code->pixels[6 * code->taille + i].couleur = (i % 2 == 0) ? noir : blanc;
        code->pixels[i * code->taille + 6].couleur = (i % 2 == 0) ? noir : blanc;
    }
}

void placement_dark_pixel(Code *code) {
    code->pixels[(code->taille - 8) * code->taille + 8].couleur = noir;
}

void dessiner_niveau_de_correction(Code *code, enum CouleurPixel couleur1, enum CouleurPixel couleur2) {
    code->pixels[8 * code->taille].couleur = couleur1;
    code->pixels[8 * code->taille + 1].couleur = couleur2;

    code->pixels[(code->taille - 1) * code->taille + 8].couleur = couleur1;
    code->pixels[(code->taille - 2) * code->taille + 8].couleur = couleur2;
}

void dessiner_mask_pattern(Code *code, enum CouleurPixel couleur1, enum CouleurPixel couleur2, enum CouleurPixel couleur3) {
    code->pixels[8 * code->taille + 2].couleur = couleur1;
    code->pixels[8 * code->taille + 3].couleur = couleur2;
    code->pixels[8 * code->taille + 4].couleur = couleur3;

    code->pixels[(code->taille - 3) * code->taille + 8].couleur = couleur1;
    code->pixels[(code->taille - 4) * code->taille + 8].couleur = couleur2;
    code->pixels[(code->taille - 5) * code->taille + 8].couleur = couleur3;
}

void dessiner_data_mode(Code *code, enum CouleurPixel couleur1, enum CouleurPixel couleur2, enum CouleurPixel couleur3, enum CouleurPixel couleur4) {
    code->pixels[(code->taille - 1) * code->taille + code->taille - 1].couleur = couleur1;
    code->pixels[(code->taille - 1) * code->taille + code->taille - 2].couleur = couleur2;
    code->pixels[(code->taille - 2) * code->taille + code->taille - 1].couleur = couleur3;
    code->pixels[(code->taille - 2) * code->taille + code->taille - 2].couleur = couleur4;
}

void placement_format_information(Code *code) {
    // https://www.youtube.com/watch?v=Rc3ul6RRANU

    // Error correction

    // les couleurs sont dites de gauche à droite et de bas en haut
    switch (code->niveau_de_correction) {
        case Low:
            dessiner_niveau_de_correction(code, blanc, noir);
            break;
        case Medium:
            dessiner_niveau_de_correction(code, blanc, blanc);
            break;
        case Quartile:
            dessiner_niveau_de_correction(code, noir, blanc);
            break;
        case High:
            dessiner_niveau_de_correction(code, noir, noir);
            break;
    }

    // Mask pattern

    // les couleurs sont dites de gauche à droite et de bas en haut
    switch (code->mask_pattern) {
        case mask_1:
            // Noir, noir, noir
            dessiner_mask_pattern(code, noir, noir, noir);
            break;
        case mask_2:
            // Noir, blanc, noir
            dessiner_mask_pattern(code, noir, blanc, noir);
            break;
        case mask_3:
            // Noir, blanc, blanc
            dessiner_mask_pattern(code, noir, blanc, blanc);
            break;
        case mask_4:
            // Blanc, blanc, noir
            dessiner_mask_pattern(code, blanc, blanc, noir);
            break;
        case mask_5:
            // Noir, noir, blanc
            dessiner_mask_pattern(code, noir, noir, blanc);
            break;
        case mask_6:
            // Blanc, blanc, blanc
            dessiner_mask_pattern(code, vert, vert, vert);
            break;
        case mask_7:
            // Blanc, noir, noir
            dessiner_mask_pattern(code, vert, jaune, jaune);
            break;
        case mask_8:
            // Blanc, noir, blanc
            dessiner_mask_pattern(code, vert, jaune, vert);
            break;
    }

    // format info (le boug n'a pas expliqué mdr)

    // pour l'instant, dessiner des pixels violets sur les emplacement du data format

    // finder pattern en haut à gauche
    code->pixels[8 * code->taille + 5].couleur = violet;
    code->pixels[8 * code->taille + 7].couleur = violet;
    code->pixels[8 * code->taille + 8].couleur = violet;

    for (int i = 0; i <= 5; i++) {
        code->pixels[i * code->taille + 8].couleur = violet;
    }
    code->pixels[7 * code->taille + 8].couleur = violet;

    // finder pattrern en haut à droite
    for (int i = (code->taille - 8); i <= (code->taille - 1); i++) {
        code->pixels[8 * code->taille + i].couleur = violet;
    }

    // finder pattern en bas à gauche
    code->pixels[(code->taille - 6) * code->taille + 8].couleur = violet;
    code->pixels[(code->taille - 7) * code->taille + 8].couleur = violet;

    // Data format

    // les couleurs sont dites dans cet ordre : bas droite, bas gauche, haut droite, haut gauche
    switch (code->data_mode) {
        case numeric:
            // Blanc, blanc, blanc, noir
            dessiner_data_mode(code, blanc, blanc, blanc, noir);
            break;
        case alphanumeric:
            // Blanc, blanc, noir, blanc
            dessiner_data_mode(code, blanc, blanc, noir, blanc);
            break;
        case _byte:
            // Noir, blanc, blanc, blanc
            dessiner_data_mode(code, blanc, noir, blanc, blanc);
            break;
        case kanji:
            // Blanc, noir, blanc, blanc
            dessiner_data_mode(code, noir, blanc, blanc, blanc);
            break;
    }

    // Nombre de caractères
    code->pixels[code->taille - 1 + code->taille * (code->taille - 3)].couleur = ((code->nombre_caracteres_binaires[1] == 1) ? noir : blanc);
    code->pixels[code->taille - 2 + code->taille * (code->taille - 3)].couleur = ((code->nombre_caracteres_binaires[2] == 1) ? noir : blanc);

    code->pixels[code->taille - 1 + code->taille * (code->taille - 4)].couleur = ((code->nombre_caracteres_binaires[3] == 1) ? noir : blanc);
    code->pixels[code->taille - 2 + code->taille * (code->taille - 4)].couleur = ((code->nombre_caracteres_binaires[4] == 1) ? noir : blanc);

    code->pixels[code->taille - 1 + code->taille * (code->taille - 5)].couleur = ((code->nombre_caracteres_binaires[5] == 1) ? noir : blanc);
    code->pixels[code->taille - 2 + code->taille * (code->taille - 5)].couleur = ((code->nombre_caracteres_binaires[6] == 1) ? noir : blanc);

    code->pixels[code->taille - 1 + code->taille * (code->taille - 6)].couleur = ((code->nombre_caracteres_binaires[7] == 1) ? noir : blanc);
    code->pixels[code->taille - 2 + code->taille * (code->taille - 6)].couleur = ((code->nombre_caracteres_binaires[8] == 1) ? noir : blanc);
}

void placement_version_information(Code *code) {
}

void constants_data(Code *code) {
    // Finder patterns
    placement_finder_patterns(code, 0); // premier finder pattern (en haut à gauche)
    placement_finder_patterns(code, code->taille - 7); // deuxième finder pattern (en haut à droite)
    placement_finder_patterns(code, (code->taille - 7) * code->taille); // troisième finder pattern (en bas à gauche)

    // White separator
    placement_white_separator(code, 0, 7, 7, 0); // premier alignment pattern (en haut à gauche)
    placement_white_separator(code, 0, code->taille - 8, 7, code->taille - 8); // deuxième alignment pattern (en haut à droite)
    placement_white_separator(code, code->taille - 7, 7, code->taille - 8, 0); // troisième alignment pattern (en bas à gauche)

    // Alignment patterns
    placement_alignement_patterns(code, code->nombre_alignement_patterns);

    // Timing patterns
    placement_timing_patterns(code);

    // Dark pixel
    placement_dark_pixel(code);

    // Format information
    placement_format_information(code);

    // Version information
    placement_version_information(code);
}

void placement_bits_data(Code *code) {

}

void placement_error_correction(Code *code) {

}

void placement_000(Code *code) {

}

void placement_repeating_pattern(Code *code) {

}

void bits_data(Code *code) {

    // Data bits
    placement_bits_data(code);

    // Error correction bits
    placement_error_correction(code);

    // 0 0 0 0
    placement_000(code);

    // Repeating pattern
    placement_repeating_pattern(code);
}

void mask(Code *code) {

}

void data_input(Code *code) {

    constants_data(code);
    bits_data(code);

    mask(code);
}

void affichage_code(Code code) {
    al_clear_to_color(BLEU);
    for (int i = 0; i < code.taille; i++) {
        for (int j = 0; j < code.taille; j++) {
            if (code.pixels[i * code.taille + j].couleur == blanc) {
                al_draw_filled_rectangle(j * TAILLE_PIXEL, i * TAILLE_PIXEL, j * TAILLE_PIXEL + TAILLE_PIXEL, i * TAILLE_PIXEL + TAILLE_PIXEL, BLANC);
            } else if (code.pixels[i * code.taille + j].couleur == noir) {
                al_draw_filled_rectangle(j * TAILLE_PIXEL, i * TAILLE_PIXEL, j * TAILLE_PIXEL + TAILLE_PIXEL, i * TAILLE_PIXEL + TAILLE_PIXEL, NOIR);
            } else if (code.pixels[i * code.taille + j].couleur == rouge) {
                al_draw_filled_rectangle(j * TAILLE_PIXEL, i * TAILLE_PIXEL, j * TAILLE_PIXEL + TAILLE_PIXEL, i * TAILLE_PIXEL + TAILLE_PIXEL, ROUGE);
            } else if (code.pixels[i * code.taille + j].couleur == vert) {
                al_draw_filled_rectangle(j * TAILLE_PIXEL, i * TAILLE_PIXEL, j * TAILLE_PIXEL + TAILLE_PIXEL, i * TAILLE_PIXEL + TAILLE_PIXEL, VERT);
            } else if (code.pixels[i * code.taille + j].couleur == bleu) {
                al_draw_filled_rectangle(j * TAILLE_PIXEL, i * TAILLE_PIXEL, j * TAILLE_PIXEL + TAILLE_PIXEL, i * TAILLE_PIXEL + TAILLE_PIXEL, BLEU);
            } else if (code.pixels[i * code.taille + j].couleur == jaune) {
                al_draw_filled_rectangle(j * TAILLE_PIXEL, i * TAILLE_PIXEL, j * TAILLE_PIXEL + TAILLE_PIXEL, i * TAILLE_PIXEL + TAILLE_PIXEL, JAUNE);
            } else if (code.pixels[i * code.taille + j].couleur == violet) {
                al_draw_filled_rectangle(j * TAILLE_PIXEL, i * TAILLE_PIXEL, j * TAILLE_PIXEL + TAILLE_PIXEL, i * TAILLE_PIXEL + TAILLE_PIXEL, VIOLET);
            }
        }
    }
    al_flip_display();
}