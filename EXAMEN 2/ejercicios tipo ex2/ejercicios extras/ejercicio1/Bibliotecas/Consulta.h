//
// Created by PC on 28/11/2026.
//

#ifndef EJERCICIO1_CONSULTA_H
#define EJERCICIO1_CONSULTA_H

#include "Fecha.h"
#include "Tratamiento.h"

struct Consulta {
    char* codigo;
    struct Fecha fecha;
    char* motivo;
    char* diagnostico;
    double costo;
    struct Tratamiento tratamiento;
};

#endif //EJERCICIO1_CONSULTA_H
