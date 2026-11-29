//
// Created by aml on 26/11/2026.
//

#ifndef EJERCICIO_PAPA_FUNCIONESAUXILIARES_H
#define EJERCICIO_PAPA_FUNCIONESAUXILIARES_H

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include "NodoJornada.h"
using namespace std;


void abrirArchLectura(const char* nombreArch, ifstream& archivo);

void insertarAlFinal(struct NodoJornada* &lista, struct Jornada jornadaAux);

char* leerCadenaExacta(ifstream &archivo, char delimitador);

void cargarJornadas(const char* nombreArch, struct NodoJornada* &lista);

void cargarActos(const char* nombreArch, struct NodoJornada* &lista);

void calcularHorarios(struct NodoJornada* &lista);

void calcularHorarioPorJornada(struct Jornada &jornada);

void recortarJornadasExcedidas(struct NodoJornada* &lista);

int buscarUltimoOpcional(struct Jornada jornada);

void eliminarActo(struct Jornada &jornada, int pos);

void recortarPorCadaJornada(struct Jornada &jornada);

void imprimirTiempo(ofstream &salida, int hora);

void imprimirActos(ofstream &salida, struct Jornada jornada, int &cantActos);

void imprimirEncabezadoJornada(ofstream &salida, struct Jornada jornada);

void imprimirResumen(ofstream &salida, int cantJornadas, int cantActos, int cantJornadasDentroDelLimite);

void abrirArchEscritura(const char* nombreArch, ofstream& archivo);

void generarReportes(struct NodoJornada* lista);

void generarReportePorCuidad(const char* nombreArch, struct NodoJornada* lista, const char* ciudad);

void liberarMemoriaLista(struct NodoJornada* &lista);

void liberarMemoriaActos(struct Jornada &jornada);


#endif //EJERCICIO_PAPA_FUNCIONESAUXILIARES_H
