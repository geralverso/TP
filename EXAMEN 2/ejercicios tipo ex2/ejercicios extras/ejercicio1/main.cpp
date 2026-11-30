#include "Bibliotecas/FuncionesAuxiliares.h"

int main() {

    struct Mascota clinica[50];
    int cantMascotas;

    registrarMascotas("ArchivosDeDatos/mascotas.csv", clinica, cantMascotas);

    registrarConsultas("ArchivosDeDatos/consultas.txt", clinica, cantMascotas);

    ordenarMascotas(clinica, cantMascotas);

    mostrarHistoriales(clinica, cantMascotas);

    mostrarErrores("ArchivosDeReporte/errores.txt", clinica, cantMascotas);


    return 0;
}
