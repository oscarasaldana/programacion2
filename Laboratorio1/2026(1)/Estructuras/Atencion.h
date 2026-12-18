
#ifndef CREARBIBLIOTECA_ATENCION_H
#define CREARBIBLIOTECA_ATENCION_H

struct Atencion {

    int idAtencion;
    int idMascota;
    int idVeterinario;
    int fecha;
    char *tipoAtencion;
    int hora;
    int minutos;
    char *estado;

};

#endif //CREARBIBLIOTECA_ATENCION_H
