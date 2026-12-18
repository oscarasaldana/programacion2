
#ifndef USARBIBLIOTECA_PARTE2_FUNCIONES_H
#define USARBIBLIOTECA_PARTE2_FUNCIONES_H

void cargarArchivo(ifstream &, const char *);
void crearArchivo(ofstream &, const char *);
void cargarInfracciones(CadenaCaracteres *, CadenaCaracteres *, int *);
char *leerCadenaExacta(ifstream &, char );
char *leerCadenaCaracter(ifstream &, char );
void qsort(int *, CadenaCaracteres *, CadenaCaracteres *, int , int );
void cambiar(int *, CadenaCaracteres *, CadenaCaracteres *, int , int );
void reporte(int *, CadenaCaracteres *, CadenaCaracteres *);
int contarCaracteres(char *);

#endif //USARBIBLIOTECA_PARTE2_FUNCIONES_H
