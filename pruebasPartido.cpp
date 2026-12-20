#include <string>
#include <iostream>
#include "pruebasPartido.h"


void pruebasIniciarYVer(Partido &p,string siglas){
    iniciar(p,siglas);
    if (verSiglas(p)!=siglas || verVotos(p)!=0 || verEscanos(p)!=0){
        cout<< "Prueba1-Error al iniciar el partido y ver sus votos/escanos"<<endl;
    }
    incrementarVotos(p,5);
    incrementarEscanos(p);
    iniciar(p,"BBB");
    if (verSiglas(p)!="BBB" || verVotos(p)!=0 || verEscanos(p)!=0){
        cout<< "Prueba2-Error al actualizar el partido y ver sus votos/escanos"<<endl;
    }
    cout<<"Iniciar y ver atributos-Pruebas finalizadas"<<endl;
}

void pruebasIncrementarVotos(Partido &p,int cantidad){
    iniciar(p,"AAA");
    incrementarVotos(p,cantidad);
    if (verVotos(p)!=cantidad){
        cout<< "Prueba1-Error al incrementar los votos"<<endl;
    }
    incrementarVotos(p,25);
    if (verVotos(p)!=cantidad+25){
        cout<< "Prueba2-Error al incrementar los votos"<<endl;
    }
    incrementarVotos(p,0);
    if (verVotos(p)!=cantidad+25){
        cout<< "Prueba3-Error al incrementar los votos"<<endl;
    }
    cout<<"Incrementar Votos-Pruebas finalizadas"<<endl;
}

void pruebasIncrementarEscanos(Partido &p){
    iniciar(p,"AAA");
    incrementarEscanos(p);
    if (verEscanos(p)!=1){
        cout<< "Prueba1-Error al incrementar los escanos"<<endl;
    }
    incrementarEscanos(p);
    incrementarEscanos(p);
    if (verEscanos(p)!=3){
        cout<< "Prueba2-Error al incrementar los escanos"<<endl;
    }
    cout<<"Incrementar Escanos-Pruebas finalizadas"<<endl;
}

void pruebasCalcularCociente(Partido p){
    
    iniciar(p,"AAA");
    if (calcularCociente(p)!=0){
        cout<<"Prueba1-Error al calcular cociente"<<endl;
    }
    incrementarVotos(p,30);
    if (calcularCociente(p)!=30){
        cout<<"Prueba2-Error al calcular cociente"<<endl;
    }
    incrementarEscanos(p);
    if (calcularCociente(p)!=15){
        cout<<"Prueba3-Error al calcular cociente"<<endl;
    }
    incrementarEscanos(p);
    incrementarEscanos(p);
    if (calcularCociente(p)!=7.5){
        cout<<"Prueba4-Error al calcular cociente"<<endl;
    }
    cout<<"Calcular Cociente-Pruebas Finalizadas"<<endl;
}
