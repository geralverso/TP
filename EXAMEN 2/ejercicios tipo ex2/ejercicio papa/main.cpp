#include "Bibliotecas/FuncionesAuxiliares.h"

int main() {

    struct NodoJornada* lista;
    cargarJornadas("ArchivosDeDatos/jornadas.csv", lista);
    cargarActos("ArchivosDeDatos/itinerario.csv", lista);

    calcularHorarios(lista);
    recortarJornadasExcedidas(lista);
    calcularHorarios(lista);

    generarReportes(lista);

    liberarMemoriaLista(lista);

    return 0;
}
