
#ifndef CREARBIBLIOTECA_ALMACEN_H
#define CREARBIBLIOTECA_ALMACEN_H

#include "ProductoStock.h"

struct Almacen {

    int nProductos;
    char *codAlmacen;

    ProductoStock productos[200];

};

#endif //CREARBIBLIOTECA_ALMACEN_H
