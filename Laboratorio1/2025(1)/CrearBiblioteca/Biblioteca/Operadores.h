
#ifndef CREARBIBLIOTECA_PARTE1_OPERADORES_H
#define CREARBIBLIOTECA_PARTE1_OPERADORES_H

void operator ! (CadenaCaracteres &);
void operator <= (CadenaCaracteres &, const char *);
void operator <= (CadenaCaracteres &, int );
void operator <= (CadenaCaracteres &, CadenaCaracteres &);
void operator += (CadenaCaracteres &, const char *);
bool operator += (CadenaCaracteres &, CadenaCaracteres &);
bool operator == (CadenaCaracteres &, const char *);
bool operator < (CadenaCaracteres &, const char *);
bool operator > (CadenaCaracteres &, const char *);
bool operator == (CadenaCaracteres &, CadenaCaracteres &);
bool operator < (CadenaCaracteres &, CadenaCaracteres &);
bool operator > (CadenaCaracteres &, CadenaCaracteres &);
int operator >> (ifstream &, CadenaCaracteres &);
void operator && (CadenaCaracteres &, CadenaCaracteres &);
void operator << (ofstream &, CadenaCaracteres &);

int compare(CadenaCaracteres &, const char *);
int compare(CadenaCaracteres &, CadenaCaracteres &);
char *leerCadenaCaracteres(ifstream &, char );

#endif //CREARBIBLIOTECA_PARTE1_OPERADORES_H
