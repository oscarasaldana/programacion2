#include "Utilidades.h"
#include "Operadores.h"

void operator >> (ifstream &arch, Curso &curso) {

    char codDocente[9];

    curso.codigo = leerCadenaCaracteres(arch,',');
    if (curso.codigo) {
        curso.nombre = leerCadenaCaracteres(arch,',');
        arch >> curso.creditos;
        arch.get();
        arch.getline(codDocente,9,',');
        curso.docente = leerCadenaCaracteres(arch,'\n');
        curso.numPresencial = 0;
        curso.numSemipresencial = 0;
        curso.numVirtual = 0;
    }

}

void operator >> (ifstream &arch, Alumno &alumno) {

    arch >> alumno.codigo;
    arch.get();
    alumno.nombre = leerCadenaCaracteres(arch,',');
    arch >> alumno.tipo;

}

char *leerCadenaCaracteres(ifstream &arch, char delimitador) {

    char cadena[60];
    char *ptrCadena;

    arch.getline(cadena,60,delimitador);
    if (arch.eof()) return nullptr;
    ptrCadena = new char [strlen(cadena) + 1];
    strcpy(ptrCadena,cadena);

    return ptrCadena;

}

bool operator > (Alumno &alumno, int codigoAlumno) {

    if (alumno.codigo == codigoAlumno) return true;
    else return false;

}

bool operator > (Curso &curso, char *codCurso) {

    char *ptrCodCurso;

    ptrCodCurso = new char[strlen(codCurso) + 1];
    strcpy(ptrCodCurso,codCurso);
    if (strcmp(ptrCodCurso,curso.codigo) == 0) return true;
    return false;

}

void operator += (Curso &curso, Alumno &alumno) {

    if (alumno.tipo == 'P') curso.presencial[curso.numPresencial++] = alumno;
    else if (alumno.tipo == 'S') curso.semipresencial[curso.numSemipresencial++]= alumno;
    else curso.vVirtual[curso.numVirtual++] = alumno;

}

int operator <= (Alumno *arrAlumnos, Alumno &alumno) {

    int i = 0;

    while (true) {
        if (arrAlumnos[i].codigo == 0) break;
        if (arrAlumnos[i].codigo == alumno.codigo) return i;
        i++;
    }
    return -1;

}

int operator <= (Curso *cursos, Curso &curso) {

    int i = 0;

    while (true) {
        if (cursos[i].codigo == nullptr) break;
        if (strcmp(cursos[i].codigo,curso.codigo) == 0) return i;
        i++;
    }
    return -1;

}

void operator ++ (Curso &curso, int) {

    int estudiantesTotales;
    double porcentaje;
    char noticiaClase1[] = "La clase se dictara en aula.";
    char noticiaClase2[] = "La clase se dictara 100% virtual";
    char *ptrNoticiaClase1, *ptrNoticiaClase2;

    estudiantesTotales = curso.numPresencial + curso.numSemipresencial + curso.numVirtual;
    porcentaje = ((double) curso.numPresencial / estudiantesTotales) * 100;
    if (porcentaje >= 50) {
        ptrNoticiaClase1 = new char [strlen(noticiaClase1) + 1];
        strcpy(ptrNoticiaClase1,noticiaClase1);
        curso.tipoFinal = ptrNoticiaClase1;
    }else {
        ptrNoticiaClase2 = new char [strlen(noticiaClase2) + 1];
        strcpy(ptrNoticiaClase2,noticiaClase2);
        curso.tipoFinal = ptrNoticiaClase2;
    }

}

void operator << (ofstream &arch, Curso &curso) {

    arch << setw(10) << curso.codigo << setw(5) << " "
                     << curso.nombre << endl
    ;
    arch << setw(4) << " " << curso.docente << endl;
    arch << setw(26) << "Alumnos presenciales: " << setw(7)
                     << curso.numPresencial << endl
    ;
    arch << setw(30) << "Alumnos semipresenciales: " << setw(3)
                     << curso.numSemipresencial << endl
    ;
    arch << setw(23) << "Alumnos virtuales: " << setw(10)
                     << curso.numVirtual << endl
    ;
    arch << setw(4) << " " << curso.tipoFinal << endl;
    arch << endl;

}
