#include "Modulo/Biblioteca/Utilidades.h"
#include "Modulo/Biblioteca/Funciones.h"

int main() {

    Producto productos[650] {};
    Empaque empaques[650] {};
    Almacen almacenes[10] {};

    cargarProductos("Archivos/productos.csv",productos);
    cargarEmpaques("Archivos/empaques.csv",empaques);
    cargarAlmacenes("Archivos/inventario.csv",almacenes);
    actualizarEmpaques(almacenes,empaques,productos);
    reporteAlmacenes("Reportes/reporteAlmacen.txt",almacenes);

    return 0;
}
