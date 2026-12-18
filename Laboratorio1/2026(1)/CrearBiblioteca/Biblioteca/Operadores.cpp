#include "Utilidades.h"
#include "Operadores.h"

istream & operator >> (ifstream &arch, Mascota &mascota) {

    int dia, mes, año, fechaNacimiento;
    char caracter;

    arch >> mascota.idMascota;
    arch.get();
    mascota.nombre = leerCadenaCaracteres(arch,',');
    mascota.raza = leerCadenaCaracteres(arch,',');
    mascota.color = leerCadenaCaracteres(arch,',');
    mascota.tipo = leerCadenaCaracteres(arch,',');
    arch >> dia >> caracter >> mes >> caracter >> año;
    fechaNacimiento = año * 10000 + mes * 100 + dia;
    mascota.fechaNacimiento = fechaNacimiento;

    return arch;

}

istream & operator >> (ifstream &arch, Veterinario &veterinario) {

    arch >> veterinario.idVeterinario;
    arch.get();
    veterinario.nombre = leerCadenaCaracteres(arch,',');
    veterinario.especialidad = leerCadenaCaracteres(arch,'\n');

    return arch;

}

istream & operator >> (ifstream &arch, Atencion &atencion) {

    static int idAtenciones = 1001;
    int dia, mes, año, fechaAtencion;
    char caracter;

    atencion.idAtencion = idAtenciones;
    arch >> atencion.idMascota;
    arch.get();
    arch >> atencion.idVeterinario;
    arch.get();
    arch >> dia >> caracter >> mes >> caracter >> año >> caracter;
    fechaAtencion = año * 10000 + mes * 100 + dia;
    atencion.fecha = fechaAtencion;
    atencion.tipoAtencion = leerCadenaCaracteres(arch,',');
    arch >> atencion.hora >> caracter >> atencion.minutos >> caracter;
    atencion.estado = leerCadenaCaracteres(arch,'\n');
    idAtenciones++;

    return arch;

}

char *leerCadenaCaracteres(ifstream &arch, char delim) {

    char cadena[60];
    char *ptrCadena;

    arch.getline(cadena,60,delim);
    if (arch.eof()) return nullptr;
    ptrCadena = new char [strlen(cadena) + 1];
    strcpy(ptrCadena,cadena);

    return ptrCadena;

}

bool operator == (const Atencion &atencionA, const Atencion &atencionB) {

    return (atencionA.idVeterinario == atencionB.idVeterinario) and
           (atencionA.fecha == atencionB.fecha) and
           (atencionA.hora == atencionB.hora) and
           (atencionA.minutos == atencionB.minutos)
    ;

}

bool operator <= (const Mascota &mascota, int fechaAtencion) {

    double fechaN, fechaA;

    fechaN = descomponerFecha(mascota.fechaNacimiento);
    fechaA = descomponerFecha(fechaAtencion);

    return (fechaA - fechaN) <= 6;

}

double descomponerFecha(int fecha) {

    int dia, mes, año;
    double fechaMes;

    dia = fecha % 100;
    mes = (fecha / 100) % 100;
    año = fecha / 10000;
    fechaMes = año * 12 + mes + (double) dia / 30;

    return fechaMes;

}

ostream & operator << (ofstream &arch, const Mascota &mascota) {

    arch << setw(10) << "ID: " << mascota.idMascota << endl;
    arch << setw(16) <<"Nombre: " << mascota.nombre << endl;
    arch << setw(14) << "Raza: " << mascota.raza << endl;
    arch << setw(15) << "Color: " << mascota.color << endl;
    arch << setw(14) << "Tipo: " << mascota. tipo << endl << endl;

    return arch;

}

ostream & operator << (ofstream &arch, const Atencion &atencion) {

    arch << "Fecha: " << atencion.fecha << ", ID: " << atencion.idAtencion
         << ", Veterinario: " << atencion.idVeterinario << ", Tipo: "
         << atencion.tipoAtencion << ", Estado: " << atencion.estado << endl
    ;

    return arch;

}
