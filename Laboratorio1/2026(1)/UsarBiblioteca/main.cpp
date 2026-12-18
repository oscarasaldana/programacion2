#include "Modulo/Biblioteca/Utilidades.h"
#include "Modulo/Biblioteca/Funciones.h"

int main() {

    Sistema sistema {};

    cargarMascotas("Archivos/Mascotas.csv",sistema);
    cargarVeterinarios("Archivos/Veterinarios.csv",sistema);
    cargarAtenciones("Archivos/Atenciones.csv",sistema);
    listaMascotasAEsterelizar("Reportes/ListaMascotasAEsterelizar.txt",sistema);
    imprimirMascotasConAtenciones("Reportes/MascotasConAtenciones.txt",sistema);

    return 0;
}
