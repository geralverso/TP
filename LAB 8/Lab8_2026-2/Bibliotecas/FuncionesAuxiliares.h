//
// Created by PC on 13/11/2026.
//

#ifndef LAB8_2026_2_FUNCIONESAUXILIARES_H
#define LAB8_2026_2_FUNCIONESAUXILIARES_H

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include "Carrera.h"
using namespace std;

#define ANCHO_REPORTE 130
#define CAP_BUFFER 100


void abrirArchLectura(const char* nombreArch, ifstream& archivo);

char* leerCadenaExacta(ifstream& archivo, char delimitador);

void cargarDistancias(ifstream &archivo, struct Carrera &carreraAux);

int insertarOrdenado(struct Carrera* arrCarreras, struct Carrera carreraAux, int &numCarreras);

void cargarCarreras(const char* nombreArch, struct Carrera* &arrCarreras, int &numCarreras);


int buscarBinarioCarrera(struct Carrera* arrCarreras, int codCarreraBuscado, int numCarreras);

int buscarCarrera(struct Carrera* arrCarreras, int codCarreraBuscado, int numCarreras);

int leerYCalcularTiempo(ifstream &entrada);

int leerYCalcularFecha(ifstream &entrada);

void procesarResultados(const char *nombreArch, struct Carrera *&arrCarreras, int numCarreras);

int buscarCorredor(struct CorredorEnCarrera *arrCorredores, int codCorredorBuscado, int numCorredores);





void procesarCorredores(const char *nombreArch, struct Carrera *&arrCarreras, int numCarreras, int fechaActual);


void intercambiar(struct CorredorEnCarrera &a, struct CorredorEnCarrera &b);

void ordenarCorredores(struct Carrera *arrCarreras, int numCarreras);


void eliminarCorredores(struct Carrera *arrCarreras, int numCarreras);

void eliminarCorredor(struct CorredorEnCarrera *arrCorredores, int &numCorredores, int pos);





void imprimirSeparador(ofstream& archivo, char c, int n);

void imprimirFecha(ofstream& archivo, int fecha);

void imprimirEncabezado(ofstream &salida);

void imprimirCarreras(ofstream &salida, struct Carrera *arrCarreras, int i);

void imprimirDistancias(ofstream &salida, struct Carrera *arrCarreras, int i);

void imprimirTiempo(ofstream& archivo, int tiempo);

void imprimirCorredores(ofstream &salida, struct Carrera *arrCarreras, int i, int tipo);



void abrirArchEscritura(const char* nombreArch, ofstream& archivo);

void generarReporte(const char* nombreArch, struct Carrera* arrCarreras, int numCarreras, int tipo);









#endif //LAB8_2026_2_FUNCIONESAUXILIARES_H
