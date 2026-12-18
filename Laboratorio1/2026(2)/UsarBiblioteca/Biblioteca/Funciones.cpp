#include "Utilidades.h"
#include "Funciones.h"
#include "Operadores.h"

void cargarArchivo(ifstream &arch, const char *nombArch) {

    arch.open(nombArch,ios::in);
    if (!arch.is_open()) {
        cout << "ERROR: No se pudo acceder al archivo " << nombArch << endl;
        exit(1);
    }

}

void crearArchivo(ofstream &arch, const char *nombArch) {

    arch.open(nombArch,ios::out);
    if (!arch.is_open()) {
        cout << "ERROR: No se pudo crear el archivo " << nombArch << endl;
        exit(2);
    }

}

void cargarProductos(const char *nombArch, Producto *productos) {

    ifstream arch;

    cargarArchivo(arch,nombArch);

    int nProductos = 0;

    Producto producto {};

    while (true) {
        arch >> producto;
        if (arch.eof()) break;
        productos[nProductos++] = producto;
    }

}

void cargarEmpaques(const char *nombArch, Empaque *empaques) {

    ifstream arch;

    cargarArchivo(arch,nombArch);

    int nEmpaques = 0;

    Empaque empaque {};

    while (true) {
        arch >> empaque;
        if (arch.eof()) break;
        empaques[nEmpaques++] = empaque;
    }

}

void cargarAlmacenes(const char *nombArch, Almacen *almacenes) {

    ifstream arch;

    cargarArchivo(arch,nombArch);

    int posAlmacen, nAlmacenes = 0;

    Almacen almacen {};
    ProductoStock productoS {};

    while (true) {
        arch >> productoS.codProducto;
        if (arch.eof()) break;
        arch.get();
        almacen.codAlmacen = leerCadenaExacta(arch,',');
        arch >> productoS.prodDisponible;
        posAlmacen = almacenes != almacen;
        if (posAlmacen == -1) {
            almacenes[nAlmacenes].codAlmacen = new char [6];
            strcpy(almacenes[nAlmacenes].codAlmacen,almacen.codAlmacen);
            almacenes[nAlmacenes] += productoS;
            nAlmacenes++;
        }
        else {
            almacenes[posAlmacen] += productoS;
        }
    }

}

char *leerCadenaExacta(ifstream &arch,char delimitador) {

    char cadena[10];
    char *ptrCadena;

    arch.getline(cadena,10,delimitador);
    if (arch.eof()) return nullptr;
    ptrCadena = new char [strlen(cadena) + 1];
    strcpy(ptrCadena,cadena);

    return ptrCadena;

}

void actualizarEmpaques(Almacen *almacenes, const Empaque *empaques, const Producto *productos) {

    for (int i = 0; almacenes[i].codAlmacen != nullptr; i++) {
        almacenes[i] <= empaques;
        almacenes[i] <= productos;
    }

}

void reporteAlmacenes(const char *nombArch, const Almacen *almacenes) {

    ofstream arch;

    crearArchivo(arch,nombArch);

    for (int i = 0; almacenes[i].codAlmacen != nullptr; i++) {
        arch << almacenes[i];
    }

}
