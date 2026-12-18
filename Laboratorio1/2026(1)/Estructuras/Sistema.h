
#ifndef USARBIBLIOTECA_SISTEMA_H
#define USARBIBLIOTECA_SISTEMA_H

#include "Mascota.h"
#include "Veterinario.h"
#include "Atencion.h"

struct Sistema {

    Mascota arrMascotas[50];
    Veterinario arrVeterinarios[50];
    Atencion arrAtenciones[50];

    int numMascotas;
    int numVeterinarios;
    int numAtenciones;

};

#endif //USARBIBLIOTECA_SISTEMA_H
