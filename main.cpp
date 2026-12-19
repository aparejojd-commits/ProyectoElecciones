#include <string>
#include <iostream>
#include "partido.h"
#include "escrutinio.h"
#include "pruebasEscrutinio.h"

using namespace std;

int main() {
    Escrutinio e;

    cargarFichero(e,"escrutinio.txt");
    if (cargarFichero){
        generarResumen(e,"resumen.txt");
        if (!generarResumen){
            cout << "Fallo al generar resumen.txt" << endl;
        }
        generarReparto(e,"reparto.txt");
        if(!generarReparto){
            cout << "Fallo al generar reparto.txt" << endl;
        }
    }else{
        cout << "NO SE HA PODIDO ABRIR escrutinio.txt" << endl;
    }    
}