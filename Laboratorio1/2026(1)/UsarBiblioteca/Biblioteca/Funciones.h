
#ifndef USARBIBLIOTECA_FUNCIONES_H
#define USARBIBLIOTECA_FUNCIONES_H

void cargarArchivo(ifstream &, const char *);
void crearArchivo(ofstream &, const char *);
void cargarMascotas(const char *, Sistema &);
void cargarVeterinarios(const char *, Sistema &);
void cargarAtenciones(const char *, Sistema &);
bool existeCruce(const Atencion *, const Atencion &, int , int &);
void listaMascotasAEsterelizar(const char *, const Sistema &);
void imprimirMascotasConAtenciones(const char *, const Sistema &);

#endif //USARBIBLIOTECA_FUNCIONES_H
