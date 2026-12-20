#include <iostream>
#include "escrutinio.h"

using namespace std;

int main() {
    Escrutinio e;

    if (cargarFichero(e, "escrutinio.txt")) {
    if (!generarResumen(e, "resumen.txt")) {
        cout << "Fallo al generar resumen.txt" << endl;
    }
    if (!generarReparto(e, "reparto.txt")) {
        cout << "Fallo al generar reparto.txt" << endl;
    }
    } else {
        cout << "NO SE HA PODIDO ABRIR escrutinio.txt" << endl;
    }
    return 0;   
}