
#ifndef CREARBIBLIOTECA_OPERADORES_H
#define CREARBIBLIOTECA_OPERADORES_H

istream & operator >> (ifstream &, Mascota &);
istream & operator >> (ifstream &, Veterinario &);
istream & operator >> (ifstream &, Atencion &);
bool operator == (const Atencion &, const Atencion &);
bool operator <= (const Mascota &, int );
ostream & operator << (ofstream &, const Mascota &);
ostream & operator << (ofstream &, const Atencion &);

char *leerCadenaCaracteres(ifstream &, char );
double descomponerFecha(int );

#endif //CREARBIBLIOTECA_OPERADORES_H
