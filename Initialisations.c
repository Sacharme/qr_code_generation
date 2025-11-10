#include "Initialisations.h"
#include "Calculs.h"

Allegro initialiser_allegro_components() {
    Allegro allegro;

    assert(al_init());
    assert(al_init_primitives_addon());
    al_init_font_addon();
    al_init_ttf_addon();
    al_install_mouse();
    al_install_keyboard();
    srand(time(NULL));

    allegro.display = al_create_display(LARGEUR_FENETRE, HAUTEUR_FENETRE);
    assert(allegro.display);

    allegro.event_queue = al_create_event_queue();
    assert(allegro.event_queue);

    allegro.timer = al_create_timer(1.0 / FPS);
    assert(allegro.timer);

    al_register_event_source(allegro.event_queue, al_get_display_event_source(allegro.display));
    al_register_event_source(allegro.event_queue, al_get_timer_event_source(allegro.timer));
    al_register_event_source(allegro.event_queue, al_get_mouse_event_source());
    al_register_event_source(allegro.event_queue, al_get_keyboard_event_source());
    al_start_timer(allegro.timer);

    al_set_window_title(allegro.display, "Qr Code");

    return allegro;
}

void convertir_donnees_en_binaire(Code *code, const char *donnees, int *donnees_binaires, int nombre_caracteres) {
    // Convertir les données du tableau en binaires
    for (int i = 0; i < code->nombre_caracteres; i++) {
        for (int j = 0; j < 8; j++) {
            code->donnees_binaires[i * 8 + j] = (code->donnees[i] >> (7 - j)) & 1;
        }
    }

    // Afficher les données normales suivit des données binaires
    printf("\nTableau de donnees binaires :\n");

    for (int i = 0; i < code->nombre_caracteres; i++) {
        printf("%c : ", code->donnees[i]);
        for (int j = 0; j < 8; j++) {
            printf("%d", code->donnees_binaires[i * 8 + j]);
        }
        printf("\n");
    }
}


Code initialiser_code() {
    Code code;

    printf("Rentrer le donnees a encoder :");
//    scanf("%s", code.donnees);
    strcpy(code.donnees, "Hello World !!!!!!!!!");

    code.nombre_caracteres = calcul_nombre_caracteres(code);

    convertir_donnees_en_binaire(&code, code.donnees, code.donnees_binaires, code.nombre_caracteres);

    code.data_mode = calcul_data_mode(code);

    enum NiveauDeCorrection niveau_de_correction = NIVEAU_DE_CORRECTION;
    code.niveau_de_correction = niveau_de_correction;

    switch (code.niveau_de_correction) {
        case Low:
            code.pourcentage_de_correction = 7;
            break;
        case Medium:
            code.pourcentage_de_correction = 15;
            break;
        case Quartile:
            code.pourcentage_de_correction = 25;
            break;
        case High:
            code.pourcentage_de_correction = 30;
            break;
    }

    code.version = calcul_version_code(code);

    code.taille = 21 + 4 * (code.version - 1);
    code.nombre_pixels = code.taille * code.taille;

    code.nombre_alignement_patterns = calcul_nombre_alignement_patterns(code);

    // Convertir le nombre de caractères en binaire
    code.nombre_caracteres_binaires[0] = 0;
    for (int i = 1; i <= 8; i++) {
        code.nombre_caracteres_binaires[i] = (code.nombre_caracteres >> (8 - i)) & 1;
    }

    code.mask_pattern = MASK_PATTERN;

    // Initialiser les pixels du qr code (allouer la mémoire)
    code.pixels = malloc(code.nombre_pixels * sizeof(Pixel));
    assert(code.pixels);

    // Initialiser les pixels en blanc
    for (int i = 0; i < code.taille; i++) {
        for (int j = 0; j < code.taille; j++) {
            code.pixels[i * code.taille + j].couleur = blanc;
        }
    }

    printf("Donnees à encoder : %s (taille %d)\n", code.donnees, code.nombre_caracteres);

    printf("\nNombre de caracteres binaires : ");
    for (int i = 1; i <= 8; i++) {
        printf("%d", code.nombre_caracteres_binaires[i]);
    }

    printf("\n");
    printf("Version : %d\n", code.version);
    printf("Taille : %d (Nombre de pixels : %d)\n", code.taille, code.nombre_pixels);
    printf("Niveau de correction : %d (Pourcentage de correction : %d)\n", code.niveau_de_correction, code.pourcentage_de_correction);
    printf("Data mode : %d\n", code.data_mode);
    printf("Nombre d'alignement patterns : %d\n", code.nombre_alignement_patterns);

    return code;
}