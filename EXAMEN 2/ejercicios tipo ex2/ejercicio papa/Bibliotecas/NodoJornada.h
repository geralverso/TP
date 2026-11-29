//
// Created by aml on 26/11/2026.
//

#ifndef EJERCICIO_PAPA_NODODOBLE_H
#define EJERCICIO_PAPA_NODODOBLE_H

#include "Jornada.h"

struct NodoJornada {
    struct Jornada jornada;
    struct NodoJornada *anterior;
    struct NodoJornada *siguiente;
};

#endif //EJERCICIO_PAPA_NODODOBLE_H
