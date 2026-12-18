
#ifndef CREARBIBLIOTECA_OPERADORES_H
#define CREARBIBLIOTECA_OPERADORES_H

istream & operator >> (ifstream &, Producto &);
istream & operator >> (ifstream &, Empaque &);
int operator != (const Almacen *, const Almacen &);
void operator += (Almacen &, const ProductoStock &);
void operator && (ProductoStock &, const Empaque *);
void operator || (ProductoStock &, const Producto *);
void operator <= (Almacen &, const Empaque *);
void operator <= (Almacen &, const Producto *);
ostream & operator << (ofstream &, const ProductoStock &);
ostream & operator << (ofstream &, const Almacen &);

char *leerCadenaCaracteres(ifstream &, char );

#endif //CREARBIBLIOTECA_OPERADORES_H
