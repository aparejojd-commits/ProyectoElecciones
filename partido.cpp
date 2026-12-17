#include <string>
#include <iostream>
#include "partido.h"
using namespace std;

typedef Partido Tvector[10];


void iniciar(Partido &p, string siglas){
    p.siglas=siglas;
    p.votos=0;
    p.escanos=0;
}

string verSiglas(Partido p){
    return p.siglas;
}

int verVotos(Partido p){
    return p.votos;
}

int verEscanos(Partido p){
    return p.escanos;
}

void incrementarVotos(Partido &p, int cantidad){
    if (cantidad>0){
        p.votos=p.votos+cantidad;
    }
}

void incrementarEscanos(Partido &p){
    p.escanos++;
}

float calcularCociente(Partido p){
    float cociente=(float)p.votos/(p.escanos+1);
    return cociente;
}