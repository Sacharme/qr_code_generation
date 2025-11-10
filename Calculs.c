#include "Calculs.h"

int calcul_nombre_caracteres(Code code) {
    return strlen(code.donnees);
}

int calcul_data_mode(Code code) {
    enum DataMode mode = numeric;
    int max = mode;

    for (int i = 0; i < code.nombre_caracteres; i++) {
        if (code.donnees[i] >= 48 && code.donnees[i] <= 57) {
            max = numeric; // 1
        }
        // si on trouve une lettre, on passe en alphanumeric
        if (code.donnees[i] >= 65 && code.donnees[i] <= 90) {
            max = alphanumeric; // 2
        }
        // si on trouve un caractère spécial, on passe en byte
        if ((code.donnees[i] >= 33 && code.donnees[i] <= 47) || (code.donnees[i] >= 58 && code.donnees[i] <= 64) || (code.donnees[i] >= 91 && code.donnees[i] <= 96) ||
            (code.donnees[i] >= 97 && code.donnees[i] <= 122) || (code.donnees[i] >= 123 && code.donnees[i] <= 126)) {
            max = _byte; // 3
        }
        // si on trouve un kanji, on passe en kanji
        if (code.donnees[i] > 127) {
            max = kanji; // 4
        }
        if (max > mode) {
            mode = max;
        }
    }

    return mode;
}

int calcul_nombre_alignement_patterns(Code code) {
    if (code.version == 1) {
        return 0;
    } else if (code.version <= 6) {
        return 1;
    } else if (code.version <= 13) {
        return 6;
    } else if (code.version <= 20) {
        return 13;
    } else if (code.version <= 40) {
        return 22;
    } else if (code.version == 40) {
        return 46;
    } else {
        printf("Version non supportée\n");
        return -1;
    }
}

int calcul_version_code(Code code) {
    int version = 1;

    // J'ai fait que les 10 premieres versions pcq flemme

    switch (code.data_mode) {
        case numeric:
            if (code.nombre_caracteres <= 41) {
                version = 1;
            } else if (code.nombre_caracteres <= 77) {
                version = 2;
            } else if (code.nombre_caracteres <= 127) {
                version = 3;
            } else if (code.nombre_caracteres <= 187) {
                version = 4;
            } else if (code.nombre_caracteres <= 255) {
                version = 5;
            } else if (code.nombre_caracteres <= 322) {
                version = 6;
            } else if (code.nombre_caracteres <= 370) {
                version = 7;
            } else if (code.nombre_caracteres <= 461) {
                version = 8;
            } else if (code.nombre_caracteres <= 552) {
                version = 9;
            } else if (code.nombre_caracteres <= 652) {
                version = 10;
            } else if (code.nombre_caracteres <= 772) {
                version = 11;
            } else if (code.nombre_caracteres <= 883) {
                version = 12;
            } else if (code.nombre_caracteres <= 1022) {
                version = 13;
            } else if (code.nombre_caracteres <= 1101) {
                version = 14;
            } else if (code.nombre_caracteres <= 1250) {
                version = 15;
            } else if (code.nombre_caracteres <= 1408) {
                version = 16;
            } else if (code.nombre_caracteres <= 1548) {
                version = 17;
            } else if (code.nombre_caracteres <= 1725) {
                version = 18;
            } else if (code.nombre_caracteres <= 1903) {
                version = 19;
            } else if (code.nombre_caracteres <= 2061) {
                version = 20;
            } else if (code.nombre_caracteres <= 2232) {
                version = 21;
            } else if (code.nombre_caracteres <= 2409) {
                version = 22;
            } else if (code.nombre_caracteres <= 2620) {
                version = 23;
            } else if (code.nombre_caracteres <= 2812) {
                version = 24;
            } else if (code.nombre_caracteres <= 3057) {
                version = 25;
            } else if (code.nombre_caracteres <= 3283) {
                version = 26;
            } else if (code.nombre_caracteres <= 3517) {
                version = 27;
            } else if (code.nombre_caracteres <= 3669) {
                version = 28;
            } else if (code.nombre_caracteres <= 3909) {
                version = 29;
            } else if (code.nombre_caracteres <= 4158) {
                version = 30;
            } else if (code.nombre_caracteres <= 4417) {
                version = 31;
            } else if (code.nombre_caracteres <= 4686) {
                version = 32;
            } else if (code.nombre_caracteres <= 4965) {
                version = 33;
            } else if (code.nombre_caracteres <= 5253) {
                version = 34;
            } else if (code.nombre_caracteres <= 5529) {
                version = 35;
            } else if (code.nombre_caracteres <= 5836) {
                version = 36;
            } else if (code.nombre_caracteres <= 6153) {
                version = 37;
            } else if (code.nombre_caracteres <= 6479) {
                version = 38;
            } else if (code.nombre_caracteres <= 6743) {
                version = 39;
            } else if (code.nombre_caracteres <= 7089) {
                version = 40;
            }
            break;
        case alphanumeric:
            if (code.nombre_caracteres <= 25) {
                version = 1;
            } else if (code.nombre_caracteres <= 47) {
                version = 2;
            } else if (code.nombre_caracteres <= 77) {
                version = 3;
            } else if (code.nombre_caracteres <= 114) {
                version = 4;
            } else if (code.nombre_caracteres <= 154) {
                version = 5;
            } else if (code.nombre_caracteres <= 195) {
                version = 6;
            } else if (code.nombre_caracteres <= 224) {
                version = 7;
            } else if (code.nombre_caracteres <= 279) {
                version = 8;
            } else if (code.nombre_caracteres <= 335) {
                version = 9;
            } else if (code.nombre_caracteres <= 395) {
                version = 10;
            } else if (code.nombre_caracteres <= 468) {
                version = 11;
            } else if (code.nombre_caracteres <= 535) {
                version = 12;
            } else if (code.nombre_caracteres <= 619) {
                version = 13;
            } else if (code.nombre_caracteres <= 667) {
                version = 14;
            } else if (code.nombre_caracteres <= 758) {
                version = 15;
            } else if (code.nombre_caracteres <= 854) {
                version = 16;
            } else if (code.nombre_caracteres <= 938) {
                version = 17;
            } else if (code.nombre_caracteres <= 1046) {
                version = 18;
            } else if (code.nombre_caracteres <= 1153) {
                version = 19;
            } else if (code.nombre_caracteres <= 1249) {
                version = 20;
            } else if (code.nombre_caracteres <= 1352) {
                version = 21;
            } else if (code.nombre_caracteres <= 1460) {
                version = 22;
            } else if (code.nombre_caracteres <= 1588) {
                version = 23;
            } else if (code.nombre_caracteres <= 1704) {
                version = 24;
            } else if (code.nombre_caracteres <= 1853) {
                version = 25;
            } else if (code.nombre_caracteres <= 1990) {
                version = 26;
            } else if (code.nombre_caracteres <= 2132) {
                version = 27;
            } else if (code.nombre_caracteres <= 2223) {
                version = 28;
            } else if (code.nombre_caracteres <= 2369) {
                version = 29;
            } else if (code.nombre_caracteres <= 2520) {
                version = 30;
            } else if (code.nombre_caracteres <= 2677) {
                version = 31;
            } else if (code.nombre_caracteres <= 2840) {
                version = 32;
            } else if (code.nombre_caracteres <= 3009) {
                version = 33;
            } else if (code.nombre_caracteres <= 3183) {
                version = 34;
            } else if (code.nombre_caracteres <= 3351) {
                version = 35;
            } else if (code.nombre_caracteres <= 3537) {
                version = 36;
            } else if (code.nombre_caracteres <= 3729) {
                version = 37;
            } else if (code.nombre_caracteres <= 3927) {
                version = 38;
            } else if (code.nombre_caracteres <= 4087) {
                version = 39;
            } else if (code.nombre_caracteres <= 4296) {
                version = 40;
            }
            break;
        case _byte:
            if (code.nombre_caracteres <= 17) {
                version = 1;
            } else if (code.nombre_caracteres <= 32) {
                version = 2;
            } else if (code.nombre_caracteres <= 53) {
                version = 3;
            } else if (code.nombre_caracteres <= 78) {
                version = 4;
            } else if (code.nombre_caracteres <= 106) {
                version = 5;
            } else if (code.nombre_caracteres <= 134) {
                version = 6;
            } else if (code.nombre_caracteres <= 154) {
                version = 7;
            } else if (code.nombre_caracteres <= 192) {
                version = 8;
            } else if (code.nombre_caracteres <= 230) {
                version = 9;
            } else if (code.nombre_caracteres <= 271) {
                version = 10;
            } else if (code.nombre_caracteres <= 321) {
                version = 11;
            } else if (code.nombre_caracteres <= 367) {
                version = 12;
            } else if (code.nombre_caracteres <= 425) {
                version = 13;
            } else if (code.nombre_caracteres <= 458) {
                version = 14;
            } else if (code.nombre_caracteres <= 520) {
                version = 15;
            } else if (code.nombre_caracteres <= 586) {
                version = 16;
            } else if (code.nombre_caracteres <= 644) {
                version = 17;
            } else if (code.nombre_caracteres <= 718) {
                version = 18;
            } else if (code.nombre_caracteres <= 792) {
                version = 19;
            } else if (code.nombre_caracteres <= 858) {
                version = 20;
            } else if (code.nombre_caracteres <= 929) {
                version = 21;
            } else if (code.nombre_caracteres <= 1003) {
                version = 22;
            } else if (code.nombre_caracteres <= 1091) {
                version = 23;
            } else if (code.nombre_caracteres <= 1171) {
                version = 24;
            } else if (code.nombre_caracteres <= 1273) {
                version = 25;
            } else if (code.nombre_caracteres <= 1367) {
                version = 26;
            } else if (code.nombre_caracteres <= 1465) {
                version = 27;
            } else if (code.nombre_caracteres <= 1528) {
                version = 28;
            } else if (code.nombre_caracteres <= 1628) {
                version = 29;
            } else if (code.nombre_caracteres <= 1732) {
                version = 30;
            } else if (code.nombre_caracteres <= 1840) {
                version = 31;
            } else if (code.nombre_caracteres <= 1952) {
                version = 32;
            } else if (code.nombre_caracteres <= 2068) {
                version = 33;
            } else if (code.nombre_caracteres <= 2188) {
                version = 34;
            } else if (code.nombre_caracteres <= 2303) {
                version = 35;
            } else if (code.nombre_caracteres <= 2431) {
                version = 36;
            } else if (code.nombre_caracteres <= 2563) {
                version = 37;
            } else if (code.nombre_caracteres <= 2699) {
                version = 38;
            } else if (code.nombre_caracteres <= 2809) {
                version = 39;
            } else if (code.nombre_caracteres <= 2953) {
                version = 40;
            }
            break;
        case kanji:
            if (code.nombre_caracteres <= 10) {
                version = 1;
            } else if (code.nombre_caracteres <= 20) {
                version = 2;
            } else if (code.nombre_caracteres <= 32) {
                version = 3;
            } else if (code.nombre_caracteres <= 48) {
                version = 4;
            } else if (code.nombre_caracteres <= 65) {
                version = 5;
            } else if (code.nombre_caracteres <= 82) {
                version = 6;
            } else if (code.nombre_caracteres <= 95) {
                version = 7;
            } else if (code.nombre_caracteres <= 118) {
                version = 8;
            } else if (code.nombre_caracteres <= 141) {
                version = 9;
            } else if (code.nombre_caracteres <= 167) {
                version = 10;
            } else if (code.nombre_caracteres <= 198) {
                version = 11;
            } else if (code.nombre_caracteres <= 226) {
                version = 12;
            } else if (code.nombre_caracteres <= 262) {
                version = 13;
            } else if (code.nombre_caracteres <= 282) {
                version = 14;
            } else if (code.nombre_caracteres <= 320) {
                version = 15;
            } else if (code.nombre_caracteres <= 361) {
                version = 16;
            } else if (code.nombre_caracteres <= 397) {
                version = 17;
            } else if (code.nombre_caracteres <= 442) {
                version = 18;
            } else if (code.nombre_caracteres <= 488) {
                version = 19;
            } else if (code.nombre_caracteres <= 528) {
                version = 20;
            } else if (code.nombre_caracteres <= 572) {
                version = 21;
            } else if (code.nombre_caracteres <= 618) {
                version = 22;
            } else if (code.nombre_caracteres <= 672) {
                version = 23;
            } else if (code.nombre_caracteres <= 721) {
                version = 24;
            } else if (code.nombre_caracteres <= 784) {
                version = 25;
            } else if (code.nombre_caracteres <= 842) {
                version = 26;
            } else if (code.nombre_caracteres <= 902) {
                version = 27;
            } else if (code.nombre_caracteres <= 940) {
                version = 28;
            } else if (code.nombre_caracteres <= 1002) {
                version = 29;
            } else if (code.nombre_caracteres <= 1066) {
                version = 30;
            } else if (code.nombre_caracteres <= 1132) {
                version = 31;
            } else if (code.nombre_caracteres <= 1201) {
                version = 32;
            } else if (code.nombre_caracteres <= 1273) {
                version = 33;
            } else if (code.nombre_caracteres <= 1347) {
                version = 34;
            } else if (code.nombre_caracteres <= 1417) {
                version = 35;
            } else if (code.nombre_caracteres <= 1496) {
                version = 36;
            } else if (code.nombre_caracteres <= 1577) {
                version = 37;
            } else if (code.nombre_caracteres <= 1661) {
                version = 38;
            } else if (code.nombre_caracteres <= 1729) {
                version = 39;
            } else if (code.nombre_caracteres <= 1817) {
                version = 40;
            }
            break;
    }
    return version;
}