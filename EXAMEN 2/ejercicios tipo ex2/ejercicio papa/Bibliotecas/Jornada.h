//
// Created by aml on 26/11/2026.
//

#ifndef EJERCICIO_PAPA_JORNADA_H
#define EJERCICIO_PAPA_JORNADA_H

#include "Acto.h"

struct Jornada {
    int dia;
    char* ciudad;
    int horaInicioEnMin;
    int horaLimiteEnMin;
    int horaFinEnMin;
    struct Acto arrActos[10];
    int cantActos;
};

#endif //EJERCICIO_PAPA_JORNADA_H
