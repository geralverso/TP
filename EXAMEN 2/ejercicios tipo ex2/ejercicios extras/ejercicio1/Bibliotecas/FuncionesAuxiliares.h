//
// Created by PC on 28/11/2026.
//

#ifndef EJERCICIO1_FUNCIONESAUXILIARES_H
#define EJERCICIO1_FUNCIONESAUXILIARES_H

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
using namespace std;

#include "Mascota.h"

#define CAP_BUFFER 60
#define ANCHO_REPORTE 50


void abrirArchLectura(const char* nombreArch, ifstream& arch);

char* leerCadenaExacta(ifstream& arch, char delimitador);

int buscarMascota(struct Mascota* clinica, int cantMascotas, const char* codMascotaBuscado);

void registrarMascotas(const char* nombreArch, struct Mascota* clinica, int &cantMascotas);

void registrarConsultas(const char* nombreArch, struct Mascota* clinica, int cantMascotas);


int calcularFecha(int dia, int mes, int anio);

void intercambiar(struct Consulta &a, struct Consulta &b);

void ordenarMascotas(struct Mascota* clinica, int cantMascotas);

void ordenarPorFecha();

void imprimirSeparador(ofstream& arch, char c, int n);

void imprimirFecha(ofstream& arch, int dia, int mes, int anio);


void abrirArchEscritura(const char* nombreArch, ofstream& arch);

void mostrarHistoriales(struct Mascota* clinica, int cantMascotas);

void generarHistorialPorMascota(const char* nombreArch, struct Mascota* clinica, int i);

void mostrarErrores(const char* nombreArch, struct Mascota* clinica, int cantMascotas);


#endif //EJERCICIO1_FUNCIONESAUXILIARES_H
