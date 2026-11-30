//
// Created by PC on 13/11/2026.
//

#ifndef LAB8_2026_2_CARRERA_H
#define LAB8_2026_2_CARRERA_H

#include "CorredorEnCarrera.h"

struct Carrera {
     int codigo;
     char* descripcion;
     int fecha;
     int arrDistancias[4];
     int cantDistancias;
     struct CorredorEnCarrera arrCorredores[100];
     int cantCorredores;
};

#endif //LAB8_2026_2_CARRERA_H
