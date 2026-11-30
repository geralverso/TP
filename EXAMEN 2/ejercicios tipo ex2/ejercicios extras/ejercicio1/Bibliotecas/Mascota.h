//
// Created by PC on 28/11/2026.
//

#ifndef EJERCICIO1_MASCOTA_H
#define EJERCICIO1_MASCOTA_H

#include "Fecha.h"
#include "Dueno.h"
#include "Consulta.h"

struct Mascota {
    char* codigo;
    char* nombre;
    char* especie;
    char* raza;
    struct Fecha fechaNacimiento;
    double peroKg;
    struct Dueno dueno;
    struct Consulta arrConsultas[10];
    int cantConsultas;
};

#endif //EJERCICIO1_MASCOTA_H
