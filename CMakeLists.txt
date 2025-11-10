cmake_minimum_required(VERSION 3.26)
project(qr_code_generation C)

set(CMAKE_C_STANDARD 99)

add_executable(qr_code_generation main.c
        Initialisations.c
        Initialisations.h
        Utilitaires.h
        Data.c
        Data.h
        Calculs.c
        Calculs.h)

target_link_libraries(qr_code_generation -lmingw32 -lallegro-5.0.10-monolith-md-debug)