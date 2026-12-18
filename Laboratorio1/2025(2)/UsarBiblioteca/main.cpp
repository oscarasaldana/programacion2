#include "Modulo/Biblioteca/Utilidades.h"
#include "Modulo/Biblioteca/Funciones.h"

int main() {

    Alumno alumnos[150] {};
    Curso cursos[50] {};

    cargarAlumnos("Archivos/Alumnos.csv",alumnos);
    cargarCursos("Archivos/Cursos.csv",cursos);
    cargarMatriculas("Archivos/Matricula.csv",cursos,alumnos);
    generarReporte("Reportes/ReporteCursos.txt",cursos);

    return 0;
}
