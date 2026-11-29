//
// Created by aml on 26/11/2026.
//

#include "FuncionesAuxiliares.h"

void abrirArchLectura(const char* nombreArch, ifstream& archivo) {
    archivo.open(nombreArch);
    if (!archivo) {
        cerr << "Error al abrir el archivo" << endl;
        exit(1);
    }
}

void insertarAlFinal(struct NodoJornada *&lista, struct Jornada jornadaAux) {
    struct NodoJornada *puntero=lista;
    struct NodoJornada *nuevo;
    nuevo=new struct NodoJornada;

    nuevo->jornada=jornadaAux;
    nuevo->siguiente=nullptr;

    if (lista==nullptr) {
        nuevo->anterior=nullptr;
        lista=nuevo;
    }
    else {
        while (puntero->siguiente!=nullptr) {
            puntero=puntero->siguiente;
        }
        nuevo->anterior=puntero;
        puntero->siguiente=nuevo;
    }
}

char * leerCadenaExacta(ifstream &archivo, char delimitador) {
    char buffer[50];
    archivo.getline(buffer, 50, delimitador);
    if (archivo.eof()) return nullptr;
    char* cadena=new char[strlen(buffer)+1];
    strcpy(cadena, buffer);
    return cadena;
}

void cargarJornadas(const char *nombreArch, struct NodoJornada *&lista) {
    ifstream entrada;
    abrirArchLectura(nombreArch, entrada);

    lista=nullptr;
    struct Jornada jornadaAux{};
    char c; int horaI, minI, horaL, minL;

    while (entrada >> jornadaAux.dia >> c) {
        jornadaAux.ciudad=leerCadenaExacta(entrada, ',');
        entrada >> horaI >> c >> minI >> c >> horaL >> c >> minL;
        jornadaAux.horaInicioEnMin=horaI*60+minI;
        jornadaAux.horaLimiteEnMin=horaL*60+minL;
        insertarAlFinal(lista, jornadaAux);
    }
}

void cargarActos(const char *nombreArch, struct NodoJornada *&lista) {
    ifstream entrada;
    abrirArchLectura(nombreArch, entrada);
    int dia, minTraslado, duracionMin;
    char c, tipo;

    while (true){
        char* codActo=leerCadenaExacta(entrada, ',');
        if (entrada.eof()) break;
        entrada >> dia >> c;
        char* nombreActo=leerCadenaExacta(entrada, ',');
        entrada >> minTraslado >> c >> duracionMin >> c >> tipo;
        entrada.ignore();

        struct NodoJornada *p=lista;
        while (p) {
            if (p->jornada.dia==dia) {
                p->jornada.arrActos[p->jornada.cantActos].minutosTraslado=minTraslado;
                p->jornada.arrActos[p->jornada.cantActos].duracionEnMin=duracionMin;
                p->jornada.arrActos[p->jornada.cantActos].tipo=tipo;
                p->jornada.arrActos[p->jornada.cantActos].codigo=new char[strlen(codActo)+1];
                strcpy(p->jornada.arrActos[p->jornada.cantActos].codigo, codActo);
                p->jornada.arrActos[p->jornada.cantActos].nombre=new char[strlen(nombreActo)+1];
                strcpy(p->jornada.arrActos[p->jornada.cantActos].nombre, nombreActo);
                p->jornada.cantActos++;
            }
            p=p->siguiente;
        }
    }
}

void calcularHorarios(struct NodoJornada *&lista) {
    struct NodoJornada* p=lista;
    while (p) {
        calcularHorarioPorJornada(p->jornada);
        p=p->siguiente;
    }
}

void calcularHorarioPorJornada(struct Jornada &jornada) {
    int horaEnMin=jornada.horaInicioEnMin;
    for (int i=0; i<jornada.cantActos; i++) {
        //CALCULAMOS EL INICIO DEL ACTO:
        jornada.arrActos[i].horaInicioEnMin = horaEnMin + jornada.arrActos[i].minutosTraslado;
        //CALCULAMOS EL FIN DEL ACTO:
        jornada.arrActos[i].horaFinEnMin = jornada.arrActos[i].horaInicioEnMin + jornada.arrActos[i].duracionEnMin;
        horaEnMin = jornada.arrActos[i].horaFinEnMin;
    }
    jornada.horaFinEnMin=horaEnMin;
}

void recortarJornadasExcedidas(struct NodoJornada *&lista) {
    struct NodoJornada* p=lista;
    while (p) {
        recortarPorCadaJornada(p->jornada);
        p=p->siguiente;
    }
}

int buscarUltimoOpcional(struct Jornada jornada) {
    for (int i=jornada.cantActos-1; i>=0; i--) { //busco desde el final hasta el inicio
        if (jornada.arrActos[i].tipo=='O') return i; //la 'O' representa OPCIONAL
    }
    return -1;
}

void eliminarActo(struct Jornada &jornada, int pos) {
    for (int i=pos; i<jornada.cantActos; i++) {
        jornada.arrActos[i]=jornada.arrActos[i+1];
    }
    jornada.cantActos--;
}

void recortarPorCadaJornada(struct Jornada &jornada) {
    int posUltimoOpcional=buscarUltimoOpcional(jornada);
    while (jornada.horaLimiteEnMin<jornada.horaFinEnMin and posUltimoOpcional!=-1) {

        //SE DESCUENTA EL MIN.TRASLADO Y LA DURACION DEL ACTO DEL FIN DE LA JORNADA:
        jornada.horaFinEnMin-=(jornada.arrActos[posUltimoOpcional].minutosTraslado +
            jornada.arrActos[posUltimoOpcional].duracionEnMin);

        //SE LIBERA LA MEMORIA DEL ACTO:
        delete [] jornada.arrActos[posUltimoOpcional].codigo;
        delete [] jornada.arrActos[posUltimoOpcional].nombre;

        //SE QUITA DEL arrActos:
        eliminarActo(jornada, posUltimoOpcional);

        posUltimoOpcional=buscarUltimoOpcional(jornada); //SI QUEDAN ACTOS OPCIONALES, SE ACTUALIZA...
    }
}

void imprimirTiempo(ofstream &salida, int hora) {
    int hh=hora/60, mm=hora%60;
    salida << right << setw(2) << setfill('0') << hh << ":" << setw(2) << mm << setfill(' ');
}

void imprimirActos(ofstream &salida, struct Jornada jornada, int &cantActos) {
    for (int i=0; i<jornada.cantActos; i++) {
        cantActos++;
        salida << left << setw(5) << jornada.arrActos[i].codigo << setw(31)
                << jornada.arrActos[i].nombre;
        imprimirTiempo(salida, jornada.arrActos[i].horaInicioEnMin); salida << " ";
        imprimirTiempo(salida, jornada.arrActos[i].horaFinEnMin);
        salida << right << setw(3) << jornada.arrActos[i].tipo << endl;
    }
}

void imprimirEncabezadoJornada(ofstream &salida, struct Jornada jornada) {
    salida << "DÍA " << left << setw(3) << jornada.dia << "Inicio: ";
    imprimirTiempo(salida, jornada.horaInicioEnMin);
    salida << "  " << "Límite: ";
    imprimirTiempo(salida, jornada.horaLimiteEnMin);
    salida << "  " << "Fin: ";
    imprimirTiempo(salida, jornada.horaFinEnMin); salida << endl;
}

void imprimirResumen(ofstream &salida, int cantJornadas, int cantActos, int cantJornadasDentroDelLimite) {
    salida << left << setw(29) << "Jornadas en la ciudad:" << cantJornadas << endl;
    salida << left << setw(29) << "Actos en la ciudad:" << cantActos << endl;
    salida << left << setw(29) << "Jornadas dentro del límite:" << cantJornadasDentroDelLimite << " de "
            << cantJornadas << endl;
}

void abrirArchEscritura(const char* nombreArch, ofstream& archivo) {
    archivo.open(nombreArch);
    if (!archivo) {
        cerr << "Error al abrir el archivo" << endl;
        exit(1);
    }
}

void generarReportes(struct NodoJornada* lista) {
    struct NodoJornada* p=lista;
    while (p) {
        char nombreArch[100]="ArchivosDeReportes/Reporte_";
        strcat(nombreArch, p->jornada.ciudad);
        strcat(nombreArch, ".txt");

        if (p->anterior==nullptr or
            (p->anterior!=nullptr and strcmp(p->anterior->jornada.ciudad, p->jornada.ciudad)!=0)) {
            generarReportePorCuidad(nombreArch, lista, p->jornada.ciudad);
        }
        p=p->siguiente;
    }
}

void generarReportePorCuidad(const char* nombreArch, struct NodoJornada* lista, const char* ciudad) {
    ofstream salida;
    abrirArchEscritura(nombreArch, salida);

    struct NodoJornada* p=lista;
    int cantJornadas=0, cantActos=0, cantJornadasDentroDelLimite=0;

    salida << "VISITA DEL PAPA LEÓN XIV AL PERÚ - ITINERARIO EN " << ciudad << "\n" << endl;
    while (p) {
        if (strcmp(p->jornada.ciudad,ciudad)==0) {
            cantJornadas++;
            imprimirEncabezadoJornada(salida, p->jornada);
            imprimirActos(salida, p->jornada, cantActos);
            salida << endl;
            if (p->jornada.horaLimiteEnMin>p->jornada.horaFinEnMin) cantJornadasDentroDelLimite++;
        }
        p=p->siguiente;
    }
    imprimirResumen(salida, cantJornadas, cantActos, cantJornadasDentroDelLimite);
}

void liberarMemoriaLista(struct NodoJornada *&lista) {
    struct NodoJornada* sale;
    while (lista) {
        sale = lista;
        lista = lista->siguiente;
        liberarMemoriaActos(sale->jornada);
        delete [] sale->jornada.ciudad;
        delete sale;
    }
}

void liberarMemoriaActos(struct Jornada &jornada) {
    for (int i=0; i<jornada.cantActos; i++) {
        delete [] jornada.arrActos[i].codigo;
        delete [] jornada.arrActos[i].nombre;
    }
}