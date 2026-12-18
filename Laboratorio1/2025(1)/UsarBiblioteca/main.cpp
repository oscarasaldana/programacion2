#include "Modulo/Biblioteca/Utilidades.h"
#include "Modulo/Biblioteca/Funciones.h"

int main() {

    int dnis[150];

    CadenaCaracteres conductores[150] {};
    CadenaCaracteres placas[150] {};

    cargarInfracciones(conductores,placas,dnis);
    reporte(dnis,conductores,placas);

    return 0;
}
