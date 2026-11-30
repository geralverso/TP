//
// Created by PC on 13/11/2026.
//

#include "FuncionesAuxiliares.h"

void abrirArchLectura(const char* nombreArch, ifstream& archivo) {
    archivo.open(nombreArch);
    if (!archivo) {
        cerr << "Error al abrir el archivo." << endl;
        exit(1);
    }
}

char * leerCadenaExacta(ifstream &archivo, char delimitador) {
    char buffer[CAP_BUFFER];
    archivo.getline(buffer, CAP_BUFFER, delimitador);
    if (archivo.eof()) return nullptr;
    char* cadena=new char[strlen(buffer)+1];
    strcpy(cadena, buffer);
    return cadena;
}

void cargarDistancias(ifstream &archivo, struct Carrera &carreraAux) {
    int numDistancias=0, distancia;
    while (true) {
        archivo >> distancia;
        carreraAux.arrDistancias[numDistancias]=distancia;
        numDistancias++;
        if (archivo.get()=='\n') break; //toma el caracter ',' o '\n'
    }
    carreraAux.cantDistancias=numDistancias;
}

int insertarOrdenado(struct Carrera *arrCarreras, struct Carrera carreraAux, int &numCarreras) {
    int pos=numCarreras-1;
    while (pos>=0 and arrCarreras[pos].fecha>carreraAux.fecha) {
        arrCarreras[pos+1]=arrCarreras[pos];
        pos--;
    }
    arrCarreras[pos+1]=carreraAux;
    numCarreras++;
    return pos+1;
}

void cargarCarreras(const char *nombreArch, struct Carrera *&arrCarreras, int &numCarreras) {
    ifstream entrada;
    abrirArchLectura(nombreArch, entrada);

    entrada >> numCarreras;
    arrCarreras = new struct Carrera[numCarreras];
    struct Carrera carreraAux{};
    char c;
    int dia, mes, anio, i=0;
    while (entrada >> carreraAux.codigo >> c) {
        carreraAux.descripcion=leerCadenaExacta(entrada, ',');
        entrada >> dia >> c >> mes >> c >> anio >> c;
        carreraAux.fecha=(anio*10000)+(mes*100)+dia;
        cargarDistancias(entrada, carreraAux);
        insertarOrdenado(arrCarreras, carreraAux, i);
    }
}

int buscarBinarioCarrera(struct Carrera *arrCarreras, int codCarreraBuscado, int numCarreras) {
    int posInicial=0, posFinal=numCarreras-1;
    while (true) {
        int posMedio=(posInicial+posFinal)/2;
        if (arrCarreras[posMedio].codigo==codCarreraBuscado) return posMedio;
        if (arrCarreras[posMedio].codigo<codCarreraBuscado) posInicial=posMedio+1;
        else posFinal=posMedio-1;
        if (posInicial>posFinal) return -1;
    }
}

int buscarCarrera(struct Carrera *arrCarreras, int codCarreraBuscado, int numCarreras) {
    for (int i=0; i<numCarreras; i++) {
        if (arrCarreras[i].codigo==codCarreraBuscado) {
            return i;
        }
    }
    return -1;
}

int leerYCalcularTiempo(ifstream &entrada) {
    int hora, min, seg; char c;
    entrada >> hora >> c >> min >> c >> seg;
    return (hora*3600)+(min*60)+seg;
}

int leerYCalcularFecha(ifstream &entrada) {
    int dia, mes, anio; char c;
    entrada >> dia >> c >> mes >> c >> anio >> c;
    return (anio*10000)+(mes*100)+dia;
}

void procesarResultados(const char *nombreArch, struct Carrera *&arrCarreras, int numCarreras) {
    ifstream entrada;
    abrirArchLectura(nombreArch, entrada);

    int codCarrera, distCarrera, codCorredor, tiempoInicio, tiempoFin, duracion;

    while (entrada >> codCarrera) {
        entrada >> distCarrera >> codCorredor;
        tiempoInicio=leerYCalcularTiempo(entrada);
        tiempoFin=leerYCalcularTiempo(entrada);

        if (tiempoFin<tiempoInicio) tiempoFin+=(24*60*60);
        duracion=tiempoFin-tiempoInicio;

        int pos=buscarCarrera(arrCarreras, codCarrera, numCarreras);
        if (pos!=-1) {
            arrCarreras[pos].arrCorredores[arrCarreras[pos].cantCorredores].corredor.codigo=codCorredor;
            arrCarreras[pos].arrCorredores[arrCarreras[pos].cantCorredores].distancia=distCarrera;
            arrCarreras[pos].arrCorredores[arrCarreras[pos].cantCorredores].duracion=duracion;
            arrCarreras[pos].cantCorredores++;
        }
    }
}

int buscarCorredor(struct CorredorEnCarrera *arrCorredores, int codCorredorBuscado, int numCorredores) {
    for (int i=0; i<numCorredores; i++) {
        if (arrCorredores[i].corredor.codigo==codCorredorBuscado) {
            return i;
        }
    }
    return -1;
}

void procesarCorredores(const char *nombreArch, struct Carrera *&arrCarreras, int numCarreras, int fechaActual) {
    ifstream entrada;
    abrirArchLectura(nombreArch, entrada);
    int codCorredor, fechaNacimiento, edad;
    char c, paisCorredor[20], nombreCorredor[50], telfCorredor[20];

    while (entrada >> codCorredor >> c) {
        entrada.getline(paisCorredor,20, ',');
        entrada.getline(nombreCorredor,50, ',');
        fechaNacimiento=leerYCalcularFecha(entrada);
        entrada.getline(telfCorredor,20, '\n');
        edad=(fechaActual-fechaNacimiento)/10000;

        for (int i=0; i<numCarreras; i++) {
            for (int j=0; j<arrCarreras[i].cantCorredores; j++) {
                int pos=buscarCorredor(arrCarreras[i].arrCorredores, codCorredor,
                    arrCarreras[i].cantCorredores);
                if (pos!=-1) {
                    strcpy(arrCarreras[i].arrCorredores[pos].corredor.nombre, nombreCorredor);
                    strcpy(arrCarreras[i].arrCorredores[pos].corredor.pais, paisCorredor);
                    strcpy(arrCarreras[i].arrCorredores[pos].corredor.telefono, telfCorredor);
                    arrCarreras[i].arrCorredores[pos].corredor.edad=edad;
                }
            }
        }
    }
}

void intercambiar(struct CorredorEnCarrera &a, struct CorredorEnCarrera &b) {
    struct CorredorEnCarrera aux=a;
    a=b, b=aux;
}

void ordenarCorredores(struct Carrera *arrCarreras, int numCarreras) {
    for (int i=0; i<numCarreras; i++) {
        for (int j=0; j<(arrCarreras[i].cantCorredores)-1; j++) {
            for (int k=j+1; k<(arrCarreras[i].cantCorredores); k++) {
                bool cond1=arrCarreras[i].arrCorredores[j].distancia>arrCarreras[i].arrCorredores[k].distancia;
                bool cond2=arrCarreras[i].arrCorredores[j].distancia==arrCarreras[i].arrCorredores[k].distancia and
                arrCarreras[i].arrCorredores[j].duracion>arrCarreras[i].arrCorredores[k].duracion;
                if (cond1 or cond2) {
                    intercambiar(arrCarreras[i].arrCorredores[j], arrCarreras[i].arrCorredores[k]);
                }
            }
        }
    }
}

void eliminarCorredores(struct Carrera *arrCarreras, int numCarreras) {
    for (int i=0; i<numCarreras; i++) {
        int j=0;
        while (j<arrCarreras[i].cantCorredores) {
            if (arrCarreras[i].arrCorredores[j].duracion==0) {
                eliminarCorredor(arrCarreras[i].arrCorredores,arrCarreras[i].cantCorredores, j);
            }
            else j++;
        }
    }
}

void eliminarCorredor(struct CorredorEnCarrera *arrCorredores, int &numCorredores, int pos) {
    for (int i=pos; i<numCorredores-1; i++) {
        arrCorredores[i]=arrCorredores[i+1];
    }
    numCorredores--;
}

void imprimirSeparador(ofstream &archivo, char c, int n) {
    for (int i=0; i<n; i++) archivo << c;
    archivo << endl;
}

void imprimirFecha(ofstream &archivo, int fecha) {
    int anio=fecha/10000, mes=(fecha%10000)/100, dia=fecha%100;
    archivo << right << setw(2) << setfill('0') << dia << "/" << setw(2) << mes << "/" << setw(4) << anio
            << setfill(' ');
}

void imprimirEncabezado(ofstream &salida) {
    imprimirSeparador(salida, '=', ANCHO_REPORTE);
    salida << right << setw((ANCHO_REPORTE+30)/2) << "REPORTE DE CARRERAS REALIZADAS" << endl;
    imprimirSeparador(salida, '=', ANCHO_REPORTE);
}

void imprimirCarreras(ofstream &salida, struct Carrera *arrCarreras, int i) {
    salida << "CARRERA:" << setw(3) << " " << arrCarreras[i].codigo << " - " << left << setw(50)
                << arrCarreras[i].descripcion << "Fecha: ";
    imprimirFecha(salida, arrCarreras[i].fecha);
    salida << setw(5) << " " << "Distancias: ";
    for (int j=0; j<arrCarreras[i].cantDistancias; j++) {
        if (arrCarreras[i].arrDistancias[j]==1) salida << "5K ";
        if (arrCarreras[i].arrDistancias[j]==2) salida << "10K ";
        if (arrCarreras[i].arrDistancias[j]==3) salida << "21K ";
        if (arrCarreras[i].arrDistancias[j]==4) salida << "42K ";
    }
    salida << endl;
}

void imprimirTiempo(ofstream &archivo, int tiempo) {
    int hora=tiempo/3600, min=(tiempo%3600)/60, seg=tiempo%60;
    archivo << right << setw(2) << setfill('0') << hora << ":" << setw(2) << min << ":" << setw(2) << seg
            << setfill(' ');
}

void imprimirCorredores(ofstream &salida, struct Carrera *arrCarreras, int i, int tipo) {
    salida << "CORREDORES" << endl;
    salida << right << setw(10) << "Codigo" << setw(20) << "Nombre" << setw(21) << "Pais" << setw(26)
            << "Edad" << setw(11) << "Distancia" << setw(10) << "Duracion" << setw(10) << "Puesto"
            << setw(15) << "Telefono" << endl;

    int puesto=0;

    imprimirSeparador(salida, '-', ANCHO_REPORTE);

    for (int j=0; j<arrCarreras[i].cantCorredores; j++) {
        salida << right << setw(3) << j+1 << left << ") " << setw(8)
                << arrCarreras[i].arrCorredores[j].corredor.codigo << setw(30);
        if (tipo==3 or tipo==4) salida << arrCarreras[i].arrCorredores[j].corredor.nombre << setw(31)
                << arrCarreras[i].arrCorredores[j].corredor.pais << setw(7)
                << arrCarreras[i].arrCorredores[j].corredor.edad;
        if (arrCarreras[i].arrCorredores[j].distancia==1) salida << setw(9) << "5K";
        else if (arrCarreras[i].arrCorredores[j].distancia==2) salida << setw(9) << "10K";
        else if (arrCarreras[i].arrCorredores[j].distancia==3) salida << setw(9) << "21K";
        else if (arrCarreras[i].arrCorredores[j].distancia==4) salida << setw(9) << "42K";
        imprimirTiempo(salida, arrCarreras[i].arrCorredores[j].duracion);

        if (tipo==4) {
            salida << setw(6) << "" << left;
            if (arrCarreras[i].arrCorredores[j].distancia==arrCarreras[i].arrCorredores[j-1].distancia) puesto++;
            salida << setw(9) << puesto << arrCarreras[i].arrCorredores[j].corredor.telefono;
        }

        if (tipo==3) salida << setw(10) << "" << arrCarreras[i].arrCorredores[j].corredor.telefono;
        salida << endl;
    }
}

void abrirArchEscritura(const char* nombreArch, ofstream& archivo) {
    archivo.open(nombreArch);
    if (!archivo) {
        cerr << "Error al abrir el archivo." << endl;
        exit(1);
    }
}

void generarReporte(const char *nombreArch, struct Carrera *arrCarreras, int numCarreras, int tipo) {
    ofstream salida;
    abrirArchEscritura(nombreArch, salida);

    imprimirEncabezado(salida);
    for (int i=0; i<numCarreras; i++) {
        imprimirCarreras(salida, arrCarreras, i);
        if (tipo==1) imprimirSeparador(salida, '=', ANCHO_REPORTE);
        else if (tipo==2 or tipo==3 or tipo==4) {
            imprimirSeparador(salida, '-', ANCHO_REPORTE);
            imprimirCorredores(salida, arrCarreras, i, tipo);
            imprimirSeparador(salida, '=', ANCHO_REPORTE);
        }
    }
}
