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


void configurar(Escrutinio &e, int escanos, float barrera, int censo){
    e.escanos = escanos;
    e.barrera = barrera;
    e.censo = censo;
}


void sumarBlancos(Escrutinio &e, int votos){
    votos = votos + e.blancos;
}


void sumarNulos(Escrutinio &e, int votos){
    votos = votos + e.nulos;
}

void sumarVotosPartido(Escrutinio &e, string siglas, int votos){
    int i = 0;
    bool enc = false;
    while(i < e.ocupadas && !enc){
        if(verSiglas(e.partidos[i]) == siglas){
            enc = true;
        } else {
            i++;
        }
    }
    if (enc){
        if(votos > 0){
            incrementarVotos(e.partidos[i], votos);
        }
    } else{
        if( e.ocupadas < MAX_PARTIDOS){
            iniciar(e.partidos[e.ocupadas], siglas);
            if(votos > 0){
                incrementarVotos(e.partidos[e.ocupadas], votos);
    
            }
            e.ocupadas++;
        }
    }
}

int numPartidos(Escrutinio e){
    return e.ocupadas;
}

Partido obtenerPartido(Escrutinio e, int i){
    return e.partidos[i];
}


int obtenerEscanos(Escrutinio e){
    return e.escanos;
}


float obtenerBarrera(Escrutinio e){
    return e.barrera;
}


int obtenerCenso(Escrutinio e){
    return e.censo;
}

int obtenerBlancos(Escrutinio e){
    return e.blancos;
}

int obtenerNulos(Escrutinio e){
    return e.nulos;
}

int votosValidos(Escrutinio e){
    int votosTotales = e.blancos;
    for(int i = 0; i < e.ocupadas;i++){
        votosTotales = votosTotales + verVotos(e.partidos[i]);
    }
    return votosTotales;
}

int votosEmitidos(Escrutinio e){
    return votosValidos(e) + e.nulos;
}

float participacion(Escrutinio e){
    float resul = 0;
    resul = votosEmitidos(e) * 100.0 / e.censo;
    return resul;
}

float porcentajePartido(Escrutinio e, string siglas){
    float porcentaje = 0.0;
    bool enc = false;
    int i = 0;
    while(i < e.ocupadas && !enc){
        if(verSiglas(e.partidos[i]) == siglas){
           enc = true;
        } else {
            i++;
        }
    }
    if(enc){
        porcentaje = verVotos(e.partidos[i]) * 100.0 / votosValidos(e);
    }
    return porcentaje;
}

int votosBarrera(Escrutinio e);

void ordenarPorVotos(Escrutinio &e);

void modificarPartido(Escrutinio &e, int i, Partido p);

bool cargarFichero(Escrutinio &e, string nombreFichero);  

bool superaBarrera(Escrutinio e, int i);