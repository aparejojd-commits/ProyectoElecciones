#include <string>
#include "partido.h"
#include "escrutinio.h"

using namespace std;

void iniciar(Escrutinio &e){
    e.ocupadas=0;
    e.escanos=0;
    e.barrera=0.0;
    e.censo=0;
    e.blancos=0;
    e.nulos=0;
}


void configurar(Escrutinio &e, int escanos, float barrera, int censo);


void sumarBlancos(Escrutinio &e, int votos);


void sumarNulos(Escrutinio &e, int votos);

void sumarVotosPartido(Escrutinio &e, string siglas, int votos);

int numPartidos(Escrutinio e);

Partido obtenerPartido(Escrutinio e, int i);


int obtenerEscanos(Escrutinio e);


float obtenerBarrera(Escrutinio e);


int obtenerCenso(Escrutinio e);

int obtenerBlancos(Escrutinio e);

int obtenerNulos(Escrutinio e);

int votosValidos(Escrutinio e);

int votosEmitidos(Escrutinio e);

float participacion(Escrutinio e);

float porcentajePartido(Escrutinio e, string siglas);

int votosBarrera(Escrutinio e);

void ordenarPorVotos(Escrutinio &e);

void modificarPartido(Escrutinio &e, int i, Partido p);

bool cargarFichero(Escrutinio &e, string nombreFichero);  

bool superaBarrera(Escrutinio e, int i);