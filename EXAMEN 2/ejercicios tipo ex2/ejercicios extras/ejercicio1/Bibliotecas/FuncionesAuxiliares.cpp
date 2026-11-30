//
// Created by PC on 28/11/2026.
//

#include "FuncionesAuxiliares.h"


void abrirArchLectura(const char* nombreArch, ifstream& arch) {
    arch.open(nombreArch);
    if (!arch) {
        cerr << "Error al abrir el archivo" << endl;
        exit(1);
    }
}

char * leerCadenaExacta(ifstream &arch, char delimitador) {
    char buffer[CAP_BUFFER];
    arch.getline(buffer, CAP_BUFFER, delimitador);
    if (arch.eof()) return nullptr;
    char* cadena=new char[strlen(buffer)+1];
    strcpy(cadena, buffer);
    return cadena;
}

int buscarMascota(struct Mascota *clinica, int cantMascotas, const char *codMascotaBuscado) {
    for (int i=0; i<cantMascotas; i++) {
        if (strcmp(clinica[i].codigo, codMascotaBuscado) == 0) {
            return i;
        }
    }
    return -1;
}

void registrarMascotas(const char *nombreArch, struct Mascota *clinica, int &cantMascotas) {
    ifstream entrada;
    abrirArchLectura(nombreArch, entrada);

    cantMascotas=0; char c;
    entrada.ignore(1000, '\n');

    while (true) {
        //SE LEEN LOS DATOS DE LA MASCOTA:
        clinica[cantMascotas].codigo=leerCadenaExacta(entrada, ',');
        if (clinica[cantMascotas].codigo==nullptr or entrada.eof()) break;
        if (buscarMascota(clinica, cantMascotas, clinica[cantMascotas].codigo)==-1) {
            clinica[cantMascotas].nombre=leerCadenaExacta(entrada, ',');
            clinica[cantMascotas].especie=leerCadenaExacta(entrada, ',');
            clinica[cantMascotas].raza=leerCadenaExacta(entrada, ',');
            entrada >> clinica[cantMascotas].fechaNacimiento.dia >> c >> clinica[cantMascotas].fechaNacimiento.mes >> c
                    >> clinica[cantMascotas].fechaNacimiento.anio >> c >> clinica[cantMascotas].peroKg >> c;

            //SE LEEN LOS DATOS DEL DUEÑO:
            entrada >> clinica[cantMascotas].dueno.dni >> c;
            clinica[cantMascotas].dueno.nombre=leerCadenaExacta(entrada, ',');
            entrada >> clinica[cantMascotas].dueno.telefono >> c;
            clinica[cantMascotas].dueno.direccion.calle=leerCadenaExacta(entrada, ',');
            entrada >> clinica[cantMascotas].dueno.direccion.numero >> c;
            clinica[cantMascotas].dueno.direccion.distrito=leerCadenaExacta(entrada, '\n');
            cantMascotas++;
        }
        else entrada.ignore(1000, '\n');
        clinica[cantMascotas].cantConsultas=0;
    }
}

void registrarConsultas(const char *nombreArch, struct Mascota *clinica, int cantMascotas) {
    ifstream entrada;
    abrirArchLectura(nombreArch, entrada);
    char c;

    while (true) {
        //SE LEE EL CODIGO DE LA MASCOTA:
        char* cod=leerCadenaExacta(entrada, '|');
        if (cod==nullptr or entrada.eof()) break;

        int posMascota=buscarMascota(clinica, cantMascotas, cod);
        if (posMascota!=-1) {
            //SE LEEN LOS DATOS DE LA CONSULTA:
            clinica[posMascota].arrConsultas[clinica[posMascota].cantConsultas].codigo=
                leerCadenaExacta(entrada, '|');
            entrada >> clinica[posMascota].arrConsultas[clinica[posMascota].cantConsultas].fecha.dia >> c
                    >> clinica[posMascota].arrConsultas[clinica[posMascota].cantConsultas].fecha.mes >> c
                    >> clinica[posMascota].arrConsultas[clinica[posMascota].cantConsultas].fecha.anio >> c;
            clinica[posMascota].arrConsultas[clinica[posMascota].cantConsultas].motivo=
                leerCadenaExacta(entrada, '|');
            clinica[posMascota].arrConsultas[clinica[posMascota].cantConsultas].diagnostico=
                            leerCadenaExacta(entrada, '|');
            entrada >> clinica[posMascota].arrConsultas[clinica[posMascota].cantConsultas].costo >> c;

            //SE LEEN LOS DATOS DEL TRATAMIENTO:
            clinica[posMascota].arrConsultas[clinica[posMascota].cantConsultas].tratamiento.nombreMedicamento=
                            leerCadenaExacta(entrada, '|');
            entrada >> clinica[posMascota].arrConsultas[clinica[posMascota].cantConsultas].tratamiento.dosisMg >> c
                    >> clinica[posMascota].arrConsultas[clinica[posMascota].cantConsultas].tratamiento.diasTratamiento;
            clinica[posMascota].cantConsultas++;
            entrada.ignore();
        }
        else entrada.ignore(1000, '\n');
    }
}

int calcularFecha(int dia, int mes, int anio) {
    return (anio*10000)+(mes*100)+dia;
}

void intercambiar(struct Consulta &a, struct Consulta &b) {
    struct Consulta aux=a;
    a=b, b=aux;
}

void ordenarMascotas(struct Mascota *clinica, int cantMascotas) {
    for (int i=0; i<cantMascotas; i++) {
        for (int j=0; j<clinica[i].cantConsultas-1; j++) {
            for (int k=j+1; k<clinica[i].cantConsultas; k++) {
                int fechaJ=calcularFecha(clinica[i].arrConsultas[j].fecha.dia, clinica[i].arrConsultas[j].fecha.mes,
                    clinica[i].arrConsultas[j].fecha.anio);
                int fechaK=calcularFecha(clinica[i].arrConsultas[k].fecha.dia, clinica[i].arrConsultas[k].fecha.mes,
                    clinica[i].arrConsultas[k].fecha.anio);
                if (fechaJ>fechaK) intercambiar(clinica[i].arrConsultas[j], clinica[i].arrConsultas[k]);
            }
        }
    }
}

void imprimirSeparador(ofstream &arch, char c, int n) {
    for (int i=0; i<n; i++) arch << c;
    arch << endl;
}

void imprimirFecha(ofstream &arch, int dia, int mes, int anio) {
    arch <<right << setw(2) << setfill('0') << dia << "/" << setw(2)<< mes << "/" << setw(4) << anio << setfill(' ');
}

void abrirArchEscritura(const char* nombreArch, ofstream& arch) {
    arch.open(nombreArch);
    if (!arch) {
        cerr << "Error al abrir el archivo" << endl;
        exit(1);
    }
}

void mostrarHistoriales(struct Mascota *clinica, int cantMascotas) {
    for (int i = 0; i < cantMascotas; i++) {
        char nombreArch[100]="ArchivosDeReporte/historial_";
        strcat(nombreArch, clinica[i].codigo);
        strcat(nombreArch, ".txt");
        generarHistorialPorMascota(nombreArch, clinica, i);
    }
}

void generarHistorialPorMascota(const char *nombreArch, struct Mascota *clinica, int i) {
    ofstream salida;
    abrirArchEscritura(nombreArch, salida);

    salida << "HISTORIAL CLINICO - " << clinica[i].codigo << " " << clinica[i].nombre
            << " (" << clinica[i].especie << ", " << clinica[i].raza << ")" << endl;
    salida << "Dueño: " << clinica[i].dueno.nombre << " DNI: " << clinica[i].dueno.dni << " "
            << clinica[i].dueno.direccion.distrito << endl;
    imprimirSeparador(salida, '-', ANCHO_REPORTE);

    double totalGastado=0;
    for (int j=0; j<clinica[i].cantConsultas; j++) {
        imprimirFecha(salida, clinica[i].arrConsultas[j].fecha.dia, clinica[i].arrConsultas[j].fecha.mes,
            clinica[i].arrConsultas[j].fecha.anio);

        salida << left << " " << clinica[i].arrConsultas[j].codigo << " " << setw(20)
                << clinica[i].arrConsultas[j].diagnostico << "S/ " << fixed << setprecision(2)
                << setw(10) << clinica[i].arrConsultas[j].costo;
        if (strcmp(clinica[i].arrConsultas[j].tratamiento.nombreMedicamento, "Ninguno")==0) salida << "-" << endl;
        else {
            salida << clinica[i].arrConsultas[j].tratamiento.nombreMedicamento << " "
                    << clinica[i].arrConsultas[j].tratamiento.dosisMg << " mg x "
                    << clinica[i].arrConsultas[j].tratamiento.diasTratamiento << " dias" << endl;
        }
        totalGastado+=clinica[i].arrConsultas[j].costo;
    }
    imprimirSeparador(salida, '-', ANCHO_REPORTE);
    salida << "Total gastado: S/ " << fixed << setprecision(2) << totalGastado << endl;
}

void mostrarErrores(const char *nombreArch, struct Mascota *clinica, int cantMascotas) {
    ofstream salida;
    abrirArchEscritura(nombreArch, salida);

    salida << "CONSULTAS RECHAZADAS" << endl;

    for (int i=0; i<cantMascotas; i++) {
        int fechaNacimiento=calcularFecha(clinica[i].fechaNacimiento.dia, clinica[i].fechaNacimiento.mes,
                clinica[i].fechaNacimiento.anio);

        for (int j=0; j<clinica[i].cantConsultas; j++) {
            int fechaConsulta=calcularFecha(clinica[i].arrConsultas[j].fecha.dia,
                clinica[i].arrConsultas[j].fecha.mes,clinica[i].arrConsultas[j].fecha.anio);

            if (fechaNacimiento>fechaConsulta) {
                salida << clinica[i].arrConsultas[j].codigo << ": "
                << "la fecha de una consulta no puede ser anterior a la fecha de nacimiento de la mascota\n";
            }
            else if (clinica[i].arrConsultas[j].costo<0) {
                salida << clinica[i].arrConsultas[j].codigo << ": "
                << "el costo de una consulta debe ser mayor que 0\n";
            }
        }
    }
}
