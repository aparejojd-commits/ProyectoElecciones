#include <string>
#include "partido.h"
#include "escrutinio.h"
#include <cmath> 
#include <fstream>
#include <iomanip>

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
    e.blancos=e.blancos+votos;
}


void sumarNulos(Escrutinio &e, int votos){
    e.nulos=e.nulos+votos;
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

int votosBarrera(Escrutinio e){
    float votosB=ceil((votosValidos(e)*obtenerBarrera(e))/100.0);
    return (int)votosB;
}

void ordenarPorVotos(Escrutinio &e){
    int i=0;
    for(i;i<e.ocupadas-1;i++){
        int max=i;
        for (int j=i+1; j < e.ocupadas; j++){
            if(verVotos(e.partidos[j]) > verVotos(e.partidos[max])){
                max=j;
            }
        }
        if (max!=i){
            Partido aux=e.partidos[i];
            e.partidos[i]=e.partidos[max];
            e.partidos[max]=aux;
        }
    }
}

void modificarPartido(Escrutinio &e, int i, Partido p){
    e.partidos[i]=p;
}

bool cargarFichero(Escrutinio &e, string nombreFichero){
    ifstream fich;
    fich.open(nombreFichero);
    bool ok=fich.is_open();
    if(ok){
        iniciar(e);
        int escanos;
        float barrera;
        int censo;
        fich>>escanos;
        fich>>barrera;
        fich>>censo;
        fich.ignore();
        configurar(e,escanos,barrera,censo);
        string mesa;
        string siglas;
        int votos;
        while (getline(fich,mesa,';')){
            getline(fich,siglas,';');
            fich>>votos;
            fich.ignore();
            if (siglas=="BLANCOS"){
                sumarBlancos(e,votos);
            }else if(siglas=="NULOS"){
                sumarNulos(e,votos);
            }else   if (siglas != "") {
                    sumarVotosPartido(e, siglas, votos);
                }
        }
        fich.close();
    }
    return ok;
}

bool superaBarrera(Escrutinio e, int i){
    bool supera=false;
    if(verVotos(e.partidos[i]) >= votosBarrera(e)){
        supera=true;
    }
    return supera;
}

bool generarResumen(Escrutinio e, string nombreFichero) {
    ofstream salida(nombreFichero);
    bool ok = salida.is_open();

    if (ok) {
        ordenarPorVotos(e);

        salida << fixed << setprecision(2);
        salida << "Electores: " << obtenerCenso(e) << endl;
        salida << "Votos emitidos: " << votosEmitidos(e) << endl;
        salida << "Votos en blanco: " << obtenerBlancos(e) << endl;
        salida << "Votos nulos: " << obtenerNulos(e) << endl;
        salida << "Participación: " << participacion(e) << "%" << endl;
        salida << "Votos válidos: " << votosValidos(e) << endl;
        salida << "Barrera electoral: " << obtenerBarrera(e) << "% (" << votosBarrera(e) << " votos)" << endl << endl;

        for (int i = 0; i < numPartidos(e); i++) {
            Partido p = obtenerPartido(e, i);
            salida << verSiglas(p) << ";" << verVotos(p) << ";" << porcentajePartido(e, verSiglas(p)) << endl;
        }
        salida.close();
    }
    return ok;
}

void filtrarPorBarrera(Escrutinio e, VPartido filtrados, int &nFiltrados){
    nFiltrados = 0;
    ordenarPorVotos(e);
    for(int i = 0; i < numPartidos(e); i++){
        if(superaBarrera(e, i)){
            filtrados[nFiltrados] = obtenerPartido(e, i);
            nFiltrados++;
        }
    }
}

bool generarReparto(Escrutinio e, string nombreFichero){
    VPartido filtrados;
    int nFiltrados = 0;
    filtrarPorBarrera(e, filtrados, nFiltrados);

    ofstream salida(nombreFichero);
    bool ok = salida.is_open();
    if(ok){
        salida << fixed << setprecision(2);
        salida << "ASIGNACIÓN" << endl;

        if(nFiltrados > 0){
            for(int j = 1; j <= obtenerEscanos(e); j++){
                int posMax = 0;
                float cocMax = calcularCociente(filtrados[posMax]);
                for(int k = 1; k < nFiltrados; k++){
                    float coc = calcularCociente(filtrados[k]);
                    if(coc > cocMax){
                        cocMax = coc;
                        posMax = k;
                    }
                }
                incrementarEscanos(filtrados[posMax]);
                salida << "Escaño " << j << ": " << verSiglas(filtrados[posMax]) << " (cociente: " << cocMax << ")" << endl;
            }
        }

        salida << "" << endl;
        salida << "COMPOSICIÓN FINAL" << endl;
        for(int i = 0; i < nFiltrados; i++){
            salida << verSiglas(filtrados[i]) << ";" << verEscanos(filtrados[i]) << endl;
        }
        salida.close();
    }
    return ok;
}