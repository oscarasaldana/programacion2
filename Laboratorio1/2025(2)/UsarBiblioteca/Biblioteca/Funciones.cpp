#include "Utilidades.h"
#include "Operadores.h"
#include "Funciones.h"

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
        cout << "ERROR: No se pudo crear al archivo " << nombArch << endl;
        exit(2);
    }

}

void cargarAlumnos(const char *nombArch, Alumno *alumnos) {

    ifstream arch;

    cargarArchivo(arch,nombArch);

    int i = 0;

    Alumno alumno {};

    while (true) {
        arch >> alumno;
        if (arch.eof()) break;
        alumnos[i++] = alumno;
    }

}

void cargarCursos(const char *nombArch, Curso *cursos) {

    ifstream arch;

    cargarArchivo(arch,nombArch);

    int i = 0;

    Curso curso {};

    while(true) {
        arch >> curso;
        if (arch.eof()) break;
        cursos[i++] = curso;
    }

}

void cargarMatriculas(const char *nombArch, Curso *cursos,  Alumno *alumnos) {

    ifstream arch;

    cargarArchivo(arch,nombArch);

    int codAlumno, posCurso, posAlumno;
    bool encontrado;

    char *ptrCodCurso;

    Curso curso {};
    Alumno alumno {};

    while (true) {
        ptrCodCurso = leerCadenaExacta(arch,',');
        if (arch.eof()) break;
        curso.codigo = ptrCodCurso;
        encontrado = encontrarCurso(cursos,ptrCodCurso);
        if (encontrado) {
            posCurso = cursos <= curso;
            arch >> codAlumno;
            alumno.codigo = codAlumno;
            arch.get();
            posAlumno = alumnos <= alumno;
            cursos[posCurso] += alumnos[posAlumno];
        }
        else while (arch.get() != '\n');
    }

}

char *leerCadenaExacta(ifstream &arch, char delimitador) {

    char cadena[7];
    char *ptrCadena;

    arch.getline(cadena,7,delimitador);
    if (arch.eof()) return nullptr;
    ptrCadena = new char [strlen(cadena) + 1];
    strcpy(ptrCadena,cadena);

    return ptrCadena;

}

bool encontrarCurso(Curso *cursos, char *ptrCodCurso) {

    int i = 0;
    bool encontrado;

    while (true) {
        encontrado = cursos[i] > ptrCodCurso;
        if (cursos[i].codigo == nullptr) break;
        if (encontrado) return encontrado;
        i++;
    }
    return encontrado;

}

void generarReporte(const char *nombArch, Curso *cursos) {

    ofstream arch;

    crearArchivo(arch,nombArch);

    int i = 0;

    while (true) {
        cursos[i]++;
        arch << cursos[i];
        if (cursos[i].codigo == nullptr) break;
        i++;
    }

}
