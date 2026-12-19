
#ifndef CODIGO_FUNCIONES_H
#define CODIGO_FUNCIONES_H

void cargarArchivo(ifstream &, const char *);
void crearArchivo(ofstream &, const char *);
void cargarVentas(char ***&);
char **leerDatosVentas(ifstream &);
void reporteVentasSinDetalle(char ***);
int contarElementos(char ***);
int encontrarPosicionVenta(char ***, const char *);
void aumentarCapacidad(char ***&,int **&, int &, int );
void cargarDetalleVentas(char ***,char ****&,int ***&);
void asignarMemoria(char ****&, int ***&, int *&, int *&, int );
void cargarDatos(char **&, int *&, char *, char *, int , int , int );
void reporteDetalleVentas(char ***, char ****, int ***);
void completarDetalleVentas(char ****&, int ***&);
char *leerCadenaCaracteres(ifstream &, char );
void reporteVentas(char ***, char ****, int ***);
void encabezado(ofstream &);
void tituloVenta(ofstream &);
void tituloProductos(ofstream &);
void miniReporteVenta(ofstream &, double , double );

#endif //CODIGO_FUNCIONES_H
