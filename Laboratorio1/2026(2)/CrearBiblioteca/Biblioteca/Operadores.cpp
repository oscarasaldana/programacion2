#include "Utilidades.h"
#include "Operadores.h"

istream & operator >> (ifstream &arch, Producto &producto) {

    arch >> producto.codProducto;
    arch.get();
    producto.nombre = leerCadenaCaracteres(arch,',');
    producto.unidad = leerCadenaCaracteres(arch,'\n');

    return arch;

}

istream & operator >> (ifstream &arch, Empaque &empaque) {

    arch >> empaque.codProducto;
    arch.get();
    empaque.nombre = leerCadenaCaracteres(arch,',');
    arch >> empaque.cantidad;

    return arch;

}

char *leerCadenaCaracteres(ifstream &arch, char delimitador) {

    char cadena[60] {};
    char *ptrCadena;

    arch.getline(cadena,60,delimitador);
    if (arch.eof()) return nullptr;
    ptrCadena = new char [strlen(cadena) + 1];
    strcpy(ptrCadena,cadena);

    return ptrCadena;

}

int operator != (const Almacen *almacenes, const Almacen &almacen) {

    for (int i = 0; almacenes[i].codAlmacen != nullptr; i++) {
        if (strcmp(almacenes[i].codAlmacen,almacen.codAlmacen) == 0) return i;
    }
    return -1;

}

void operator += (Almacen &almacen, const ProductoStock &productoS) {

    almacen.productos[almacen.nProductos] = productoS;
    almacen.nProductos++;

}

void operator && (ProductoStock &productoS, const Empaque *empaque) {

    for (int i = 0; empaque[i].nombre != nullptr; i++) {
        if (empaque[i].codProducto == productoS.codProducto) {
            productoS.numPaquetes = productoS.prodDisponible / empaque[i].cantidad;
            productoS.prodSobrante = productoS.prodDisponible % empaque[i].cantidad;
            break;
        }
    }

}

void operator || (ProductoStock &productoS, const Producto *producto) {

    for (int i = 0; producto[i].nombre != nullptr; i++) {
        if (producto[i].codProducto == productoS.codProducto) {
            productoS.nombre = new char [strlen(producto[i].nombre) + 1];
            strcpy(productoS.nombre,producto[i].nombre);
            break;
        }
    }

}

void operator <= (Almacen &almacen, const Empaque *empaque) {

    for (int i = 0; i < almacen.nProductos; i++) {
        almacen.productos[i] && empaque;
    }

}

void operator <= (Almacen &almacen, const Producto *producto) {

    for (int i = 0; i < almacen.nProductos; i++) {
        almacen.productos[i] || producto;
    }

}

ostream & operator << (ofstream &arch, const ProductoStock &productoS) {

    arch << "Codigo del Producto:  " << productoS.codProducto << endl;
    arch << "Nombre del Producto:  " << productoS.nombre << endl;
    arch << "Stock Total:          " << productoS.prodDisponible << endl;
    arch << endl;
    arch << "Stock en Paquetes: " << endl;
    arch << "Paquetes:             " << productoS.numPaquetes << endl;
    arch << "Unidades:             " << productoS.prodSobrante << endl;

    return arch;

}

ostream & operator << (ofstream &arch, const Almacen &almacen) {

    arch << "Almacen:             " << almacen.codAlmacen << endl;
    arch << "Numero de Productos: " << almacen.nProductos << endl;
    arch << setfill('=') << setw(45) << "=" << setfill(' ') << endl;
    arch << "Detalle de Productos: " << endl;
    arch << setfill('=') << setw(45) << "=" << setfill(' ') << endl;
    for (int i = 0; i < almacen.nProductos; i++) {
        arch << almacen.productos[i];
        if (i < almacen.nProductos - 1) {
            arch << setfill('-') << setw(45) << "-" << setfill(' ') << endl;
        }
        else {
            arch << setfill('=') << setw(45) << "=" << setfill(' ') << endl;
        }
    }

    return arch;

}
