#include "Utilidades.h"
#include "Funciones.h"

#define Capacidad (5)
#define noEncontrado (-1)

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
        cout << "ERROR: No se pudo crear el archivo " << nombArch << endl;
        exit(2);
    }

}

void cargarVentas(char ***&ventas) {

    ifstream arch;

    cargarArchivo(arch,"Archivos/Ventas.csv");

    int nVentas = 0;

    char **bVentas[120];

    while (true) {
        bVentas[nVentas] = leerDatosVentas(arch);
        if (arch.eof()) break;
        nVentas++;
    }
    ventas = new char **[nVentas + 1] {};
    for (int i = 0; i < nVentas; i++) ventas[i] = bVentas[i];

}

char **leerDatosVentas(ifstream &arch) {

    char *codVenta, *codCliente, *fechaVenta, *canalVenta;
    char **ventas;

    codVenta = leerCadenaCaracteres(arch,',');
    if (arch.eof()) return nullptr;
    codCliente = leerCadenaCaracteres(arch,',');
    fechaVenta = leerCadenaCaracteres(arch,',');
    canalVenta = leerCadenaCaracteres(arch,'\n');
    ventas = new char *[4] {};
    ventas[0] = codVenta;
    ventas[1] = codCliente;
    ventas[2] = fechaVenta;
    ventas[3] = canalVenta;

    return ventas;

}

void reporteVentasSinDetalle(char ***ventas) {

    ofstream arch;

    crearArchivo(arch,"Reportes/ReporteVentas.txt");

    arch << setw(35) << "Reporte Simple de Ventas" << endl;
    arch << setfill('=') << setw(50) << "=" << setfill(' ') << endl;
    for (int a = 0; ventas[a] != nullptr; a++) {
        arch << left << setw(10) << ventas[a][0] << setw(10) << ventas[a][1]
             << setw(10) << ventas[a][2] << ventas[a][3] << right << endl
        ;
        arch << endl;
    }

}

void cargarDetalleVentas(char ***ventas,char ****&detalleVentasTexto,int ***&detalleVentasValores) {

    ifstream arch;

    cargarArchivo(arch,"Archivos/DetalleVentas.csv");

    int nElementos, unidades, cantComprada, posVenta, descuento;
    char caracter;

    int *nDetalles, *capacidad;
    char *codVenta, *codProducto, *presentacion;

    nElementos = contarElementos(ventas);
    asignarMemoria(detalleVentasTexto,detalleVentasValores,nDetalles,capacidad,nElementos);
    while (true) {
        codVenta = leerCadenaCaracteres(arch,',');
        if (arch.eof()) break;
        posVenta = encontrarPosicionVenta(ventas,codVenta);
        if (posVenta != noEncontrado) {
            codProducto = leerCadenaCaracteres(arch,',');
            presentacion = leerCadenaCaracteres(arch,',');
            arch >> unidades >> caracter >> cantComprada
                 >> caracter >> descuento >> caracter
            ;
            arch.get();
            if (nDetalles[posVenta] == capacidad[posVenta] - 1) {
                aumentarCapacidad(detalleVentasTexto[posVenta],
                                  detalleVentasValores[posVenta],
                                  capacidad[posVenta],nDetalles[posVenta])
                ;
            }
            cargarDatos(detalleVentasTexto[posVenta][nDetalles[posVenta]],
                        detalleVentasValores[posVenta][nDetalles[posVenta]],
                        codProducto,presentacion,unidades,cantComprada,
                        descuento)
            ;
            nDetalles[posVenta]++;
        }
        else while (arch.get() != '\n');
    }

}

void asignarMemoria(char ****&detalleVentasTexto, int ***&detalleVentasValores, int *&nDetalles,
                    int *&capacidad, int nElementos) {

    detalleVentasTexto = new char ***[nElementos + 1] {};
    detalleVentasValores = new int **[nElementos + 1] {};
    nDetalles = new int [nElementos + 1] {};
    capacidad = new int [nElementos + 1];
    for (int i = 0; i < nElementos; i++) capacidad[i] = 1;

}

int contarElementos(char ***ventas) {

    int contador = 0;

    for (int i = 0; ventas[i] != nullptr; i++) contador++;

    return contador;

}

int encontrarPosicionVenta(char ***ventas, const char *codVenta) {

    for (int i = 0; ventas[i] != nullptr; i++) {
        if (strcmp(ventas[i][0],codVenta) == 0) return i;
    }
    return noEncontrado;

}

void aumentarCapacidad(char ***&detalleVentasTexto,int **&detalleVentasValores, int &capacidad,
                       int nDetalles) {

    int **bDetalleValores;
    char ***bDetalleTextos;

    capacidad += Capacidad;
    if (!detalleVentasTexto and !detalleVentasValores) {
        detalleVentasTexto = new char **[capacidad] {};
        detalleVentasValores = new int *[capacidad] {};
    }
    else {
        bDetalleTextos = new char **[capacidad] {};
        bDetalleValores = new int *[capacidad] {};
        for (int i = 0; i < nDetalles; i++) {
            bDetalleTextos[i] = detalleVentasTexto[i];
            bDetalleValores[i] = detalleVentasValores[i];
        }
        delete [] detalleVentasTexto;
        delete [] detalleVentasValores;
        detalleVentasTexto = bDetalleTextos;
        detalleVentasValores = bDetalleValores;
    }

}

void cargarDatos(char **&detalleVentasTexto, int *&detalleVentasValores, char *codProducto,
                 char *presentacion, int unidades, int cantComprada, int descuento) {

    detalleVentasTexto = new char *[4] {};
    detalleVentasValores = new int [5] {};

    detalleVentasTexto[0] = codProducto;
    detalleVentasTexto[1] = presentacion;
    detalleVentasTexto[2] = nullptr;
    detalleVentasTexto[3] = nullptr;

    detalleVentasValores[0] = unidades;
    detalleVentasValores[1] = cantComprada;
    detalleVentasValores[2] = descuento;
    detalleVentasValores[3] = 0;
    detalleVentasValores[4] = 0;

}

void reporteDetalleVentas(char ***ventas, char ****detalleVentasTexto, int ***detalleVentasValores) {

    ofstream arch;

    crearArchivo(arch,"Reportes/ReporteVentasConDetalle.txt");

    arch << setw(50) << "Reporte Simple de Ventas con Detalles" << endl;
    arch << setfill('=') << setw(60) << "=" << setfill(' ') << endl;
    for (int a = 0; ventas[a] != nullptr; a++) {
        arch << left << setw(10) << ventas[a][0] << setw(10) << ventas[a][1]
             << setw(10) << ventas[a][2] << ventas[a][3] << right << endl
        ;
        arch << endl;
        if (detalleVentasTexto[a]) {
            for (int c = 0; detalleVentasTexto[a][c] != nullptr; c++) {
                arch << setw(5) << " " << detalleVentasTexto[a][c][0] << " "
                     << detalleVentasTexto[a][c][1] << " "
                     << detalleVentasValores[a][c][0] << " "
                     << detalleVentasValores[a][c][1] << " "
                     << detalleVentasValores[a][c][2] << endl
                ;
            }
            arch << endl;
        }
    }

}

void completarDetalleVentas(char ****&detalleVentasTexto, int ***&detalleVentasValores) {

    ifstream arch;

    cargarArchivo(arch,"Archivos/Productos.csv");

    int costoUnitario, precioUnitario;
    char caracter;

    char *codProducto, *descripcion, *categoria;

    while (true) {
        codProducto = leerCadenaCaracteres(arch,',');
        if (arch.eof()) break;
        descripcion = leerCadenaCaracteres(arch,',');
        categoria = leerCadenaCaracteres(arch,',');
        arch >> costoUnitario >> caracter >> precioUnitario;
        arch.get();
        for (int a = 0; detalleVentasTexto[a] != nullptr; a++) {
            for (int b = 0; detalleVentasTexto[a][b] != nullptr; b++) {
                if (strcmp(detalleVentasTexto[a][b][0],codProducto) == 0) {
                    detalleVentasTexto[a][b][2] = descripcion;
                    detalleVentasTexto[a][b][3] = categoria;
                    detalleVentasValores[a][b][3] = costoUnitario;
                    detalleVentasValores[a][b][4] = precioUnitario;
                }
            }
        }
    }

}

char *leerCadenaCaracteres(ifstream &arch, char delimitador) {

    char cadena[40] {};
    char *ptrCadena;

    arch.getline(cadena,40,delimitador);
    if (arch.eof()) return nullptr;
    ptrCadena = new char [strlen(cadena) + 1];
    strcpy(ptrCadena,cadena);

    return ptrCadena;

}

void reporteVentas(char ***ventas, char ****detalleVentasTexto, int ***detalleVentasValores) {

    ofstream arch;

    crearArchivo(arch,"Reportes/ReporteVentasCompleto.txt");

    double costoTotal, precioTotal;

    encabezado(arch);
    for (int a = 0; ventas[a] != nullptr; a++) {
        tituloVenta(arch);
        arch << setw(5) << " " << left << setw(26) << ventas[a][0]
             << setw(21) << ventas[a][1] << setw(27) << ventas[a][2]
             << ventas[a][3] << right << endl
        ;
        arch << setfill('-') << setw(155) << '-' << setfill(' ') << endl;
        tituloProductos(arch);
        costoTotal = 0;
        precioTotal = 0;
        if (detalleVentasTexto[a]) {
            for (int c = 0; detalleVentasTexto[a][c] != nullptr; c++) {
                arch << left << setw(10) << detalleVentasTexto[a][c][0]
                     << setw(36) << detalleVentasTexto[a][c][2]
                     << setw(15) << detalleVentasTexto[a][c][1]
                     << setw(17) << detalleVentasTexto[a][c][3]
                     << setw(17) << detalleVentasValores[a][c][0]
                     << setw(17) << detalleVentasValores[a][c][1]
                     << setw(17) << detalleVentasValores[a][c][3]
                     << setw(17) << detalleVentasValores[a][c][4]
                     << detalleVentasValores[a][c][2] << "%" << right << endl
                ;
                costoTotal += detalleVentasValores[a][c][0] * detalleVentasValores[a][c][1] *
                              detalleVentasValores[a][c][3]
                ;
                precioTotal += detalleVentasValores[a][c][0] * detalleVentasValores[a][c][1] *
                               detalleVentasValores[a][c][4] * (1 - detalleVentasValores[a][c][2] / 100.00)
                ;

            }
            miniReporteVenta(arch,costoTotal,precioTotal);
        }
    }

}

void encabezado(ofstream &arch) {

    arch << setw(77) << "PackMart S.A." << endl;
    arch << setw(80) << "REGISTRO DE VENTAS" << endl;
    arch << setfill('=') << setw(155) << "=" << setfill(' ') << endl;

}

void tituloVenta(ofstream &arch) {

    arch << left << setw(25) << "CODIGO DE VENTA"
         << setw(25) << "CODIGO DEL CLIENTE"
         << setw(25) << "FECHA DE VENTA"
         << "CANAL DE VENTA" << right << endl
    ;

}

void tituloProductos(ofstream &arch) {

    arch << "PRODUCTOS COMPRADOS: " << endl;
    arch << left << setw(10) << "CODIGO" << setw(34) << "DESCRIPCION"
         << setw(17) << "PRESENTACION" << setw(14) << "CATEGORIA"
         << setw(17) << "UNID X PRES" << setw(17) << "CANTIDAD"
         << setw(16) << "COSTO UNIT" << setw(18) << "PRECIO UNIT"
         << "DESCUENTO" << right << endl
    ;

}

void miniReporteVenta(ofstream &arch, double costoTotal, double precioTotal) {

    arch << setfill('-') << setw(155) << '-' << setfill(' ') << endl;
    arch << "COSTO TOTAL:     " << costoTotal << endl;
    arch << "PRECIO TOTAL:    " << precioTotal << endl;
    arch << "GANANCIA TOTAL:  " << precioTotal - costoTotal << endl;
    arch << setfill('=') << setw(155) << '=' << setfill(' ') << endl;

}

