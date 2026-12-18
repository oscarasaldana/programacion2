
#ifndef CREARBIBLIOTECA_PARTE1_OPERADORES_H
#define CREARBIBLIOTECA_PARTE1_OPERADORES_H

void operator >> (ifstream &, Curso &);
void operator >> (ifstream &, Alumno &);
bool operator > (Alumno &, int );
bool operator > (Curso &, char *);
void operator += (Curso &, Alumno &);
int operator <= (Alumno *, Alumno &);
int operator <= (Curso *, Curso &);
void operator ++ (Curso &, int);
void operator << (ofstream &, Curso &);

char *leerCadenaCaracteres(ifstream &, char );

#endif //CREARBIBLIOTECA_PARTE1_OPERADORES_H
