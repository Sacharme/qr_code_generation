#ifndef QR_CODE_GENERATION_CALCULS_H
#define QR_CODE_GENERATION_CALCULS_H

#include "Utilitaires.h"

int calcul_nombre_caracteres(Code code);

int calcul_data_mode(Code code);

int calcul_nombre_alignement_patterns(Code code);

int calcul_version_code(Code code);

#endif