
#ifndef CREARBIBLIOTECA_PARTE1_CURSOS_H
#define CREARBIBLIOTECA_PARTE1_CURSOS_H

#include "Alumno.h"

struct Curso {

    char *codigo;
    char *nombre;
    double creditos;
    char *docente;

    Alumno presencial[50];
    Alumno semipresencial[50];
    Alumno vVirtual[50];

    int numPresencial;
    int numSemipresencial;
    int numVirtual;
    char *tipoFinal;

};

#endif //CREARBIBLIOTECA_PARTE1_CURSOS_H
