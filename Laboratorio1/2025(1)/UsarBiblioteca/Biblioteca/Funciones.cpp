#include "Utilidades.h"
#include "Operadores.h"
#include "Funciones.h"

void cargarArchivo(ifstream &arch, const char *nombArch) {

    arch.open(nombArch,ios::in);
    if (not arch.is_open()) {
        cout << "ERROR: No se pudo acceder al archivo " << nombArch << endl;
        exit(1);
    }

}

void crearArchivo(ofstream &arch, const char *nombArch) {

    arch.open(nombArch,ios::out);
    if (not arch.is_open()) {
        cout << "ERROR: No se pudo crear el archivo " << nombArch << endl;
        exit(2);
    }

}

void cargarInfracciones(CadenaCaracteres *conductores, CadenaCaracteres *placas, int *dnis) {

    ifstream arch;

    cargarArchivo(arch,"Archivos/InfraccionesDeTransito.txt");

    int codInfraccion, nConductores = 0;
    bool primeraCadena;

    char *cadenaCaracter, caracter;

    while (true) {
        arch >> dnis[nConductores];
        if (arch.eof()) break;
        primeraCadena = true;
        while (true) {
            arch >> ws;
            caracter = arch.peek();
            if (caracter >= '0' and caracter <= '9') break;
            cadenaCaracter = leerCadenaExacta(arch,' ');
            if (primeraCadena) {
                !conductores[nConductores];
                conductores[nConductores] <= cadenaCaracter;
                primeraCadena = false;
            }else {
                conductores[nConductores] += cadenaCaracter;
            }
        }
        arch >> codInfraccion;
        arch >> ws;
        cadenaCaracter = leerCadenaCaracter(arch,'\n');
        placas[nConductores] <= cadenaCaracter;
        nConductores++;
    }
    qsort(dnis,conductores,placas,0,nConductores - 1);

}

char *leerCadenaExacta(ifstream &arch, char delimitador) {

    char cadena[30];
    char *ptrCadena;

    arch.getline(cadena,30,delimitador);
    if (cadena[0] >= 'a' and cadena[0] <= 'z') cadena[0] -= 'a' - 'A';
    for (int i = 1; cadena[i] != '\0'; i++) {
        if (cadena[i] >= 'A' and cadena[i] <= 'Z') cadena[i] += 'a' - 'A';
    }
    if (arch.eof()) return nullptr;
    ptrCadena = new char [strlen(cadena) + 1];
    strcpy(ptrCadena,cadena);

    return ptrCadena;

}

char *leerCadenaCaracter(ifstream &arch, char delimitador) {

    char cadena[30];
    char *ptrCadena;

    arch.getline(cadena,30,delimitador);
    if (arch.eof()) return nullptr;
    ptrCadena = new char [strlen(cadena) + 1];
    strcpy(ptrCadena,cadena);

    return ptrCadena;

}

void qsort(int *dnis, CadenaCaracteres *conductores, CadenaCaracteres *placas, int inicio, int final) {

    int medio, puntero;

    if (inicio >= final) return;

    medio = (inicio + final) / 2;
    puntero = inicio;
    cambiar(dnis,conductores,placas,inicio,medio);
    for (int i = inicio + 1; i <= final; i++) {
        if (strcmp(conductores[i].cadena,conductores[inicio].cadena) < 0) {
            puntero++;
            cambiar(dnis,conductores,placas,i,puntero);
        }
    }
    cambiar(dnis,conductores,placas,inicio,puntero);
    qsort(dnis,conductores,placas,inicio,puntero - 1);
    qsort(dnis,conductores,placas,puntero + 1,final);

}

void cambiar(int *dnis, CadenaCaracteres *conductores, CadenaCaracteres *placas, int a, int b) {

    int dniAux;

    dniAux = dnis[a];
    dnis[a] = dnis[b];
    dnis[b] = dniAux;

    conductores[a] && conductores[b];
    placas[a] && placas[b];

}

void reporte(int *dnis, CadenaCaracteres *conductores, CadenaCaracteres *placas) {

    ofstream arch;

    crearArchivo(arch,"Reportes/ReporteDeTransito.txt");

    int contador;

    arch << setw(50) << "REPORTE DE INFRACCIONES DE TRANSITO" << endl;
    arch << setfill('=') << setw(70) << "=" << setfill(' ') << endl;
    arch << "DNI" << setw(25) << "INFRACTOR" << setw(35) << "PLACA" << endl;
    arch << setfill('-') << setw(70) << "-" << setfill(' ') << endl;

    for (int i = 0; conductores[i].cadena != nullptr; i++) {
        arch << dnis[i] << setw(5) << " ";
        arch << conductores[i];
        contador = contarCaracteres(conductores[i].cadena);
        arch << setw(51 - contador);
        arch << placas[i];
        arch << endl;
    }

}

int contarCaracteres(char *cadena) {

    int contador = 0;

    for (int i = 0; cadena[i] != '\0'; i++) {
        contador++;
    }

    return contador;

}
