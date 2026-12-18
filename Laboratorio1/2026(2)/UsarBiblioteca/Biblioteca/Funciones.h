
#ifndef USARBIBLIOTECA_FUNCIONES_H
#define USARBIBLIOTECA_FUNCIONES_H

void cargarArchivo(ifstream &, const char *);
void crearArchivo(ofstream &, const char *);
void cargarProductos(const char *, Producto *);
void cargarEmpaques(const char *, Empaque *);
void cargarAlmacenes(const char *, Almacen *);
char *leerCadenaExacta(ifstream &,char );
void actualizarEmpaques(Almacen *, const Empaque *, const Producto *);
void reporteAlmacenes(const char *, const Almacen *);

#endif //USARBIBLIOTECA_FUNCIONES_H
