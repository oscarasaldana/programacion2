#include "Modulo/Biblioteca/Utilidades.h"
#include "Modulo/Biblioteca/Funciones.h"

int main() {

    int ***detalleVentasValores;
    char ***ventas, ****detalleVentasTexto;

    cargarVentas(ventas);
    reporteVentasSinDetalle(ventas);
    cargarDetalleVentas(ventas,detalleVentasTexto,detalleVentasValores);
    reporteDetalleVentas(ventas,detalleVentasTexto,detalleVentasValores);
    completarDetalleVentas(detalleVentasTexto,detalleVentasValores);
    reporteVentas(ventas,detalleVentasTexto,detalleVentasValores);

    return 0;
}

