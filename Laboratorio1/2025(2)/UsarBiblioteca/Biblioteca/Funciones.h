
#ifndef USARBIBLIOTECA_PARTE2_FUNCIONES_H
#define USARBIBLIOTECA_PARTE2_FUNCIONES_H

void cargarArchivo(ifstream &, const char *);
void crearArchivo(ofstream &, const char *);
void cargarAlumnos(const char *, Alumno *);
void cargarCursos(const char *, Curso *);
void cargarMatriculas(const char *, Curso *,  Alumno *);
char *leerCadenaExacta(ifstream &, char );
bool encontrarCurso(Curso *, char *);
void generarReporte(const char *, Curso *);

#endif //USARBIBLIOTECA_PARTE2_FUNCIONES_H
