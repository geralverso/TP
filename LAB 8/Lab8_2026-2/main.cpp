#include "Bibliotecas/FuncionesAuxiliares.h"

int main() {

    struct Carrera *arrCarreras;
    int numCarreras;

    cargarCarreras("ArchivosDeDatos/carreras.csv", arrCarreras, numCarreras);

    generarReporte("ArchivosDeReporte/reporteCarreras.txt", arrCarreras, numCarreras, 1);

    procesarResultados("ArchivosDeDatos/resultados.txt", arrCarreras, numCarreras);

    generarReporte("ArchivosDeReporte/reporteResultados.txt", arrCarreras, numCarreras, 2);

    procesarCorredores("ArchivosDeDatos/corredores.csv", arrCarreras, numCarreras, 20261113);

    generarReporte("ArchivosDeReporte/reporteCorredores.txt", arrCarreras, numCarreras, 3);

    ordenarCorredores(arrCarreras, numCarreras);
    eliminarCorredores(arrCarreras, numCarreras);

    generarReporte("ArchivosDeReporte/reporteFinal.txt", arrCarreras, numCarreras, 4);






    return 0;
}
