#ifndef PRUEBASPARTIDO_H
#define PRUEBASPARTIDO_H

#include <string>
#include "partido.h"
using namespace std;


//Prueba para comprobar que al iniciar un partido se almacena correctamente "siglas" y que los votos y escaños se inicializan a 0
//Prueba1---Inicias un partido y compruebas con verSiglas que sus siglas se han añadido bien, y con verVotos y verEscanos que estan inicializados a 0
//Prueba2---Al partido iniciado anteriormente le incrementamos 5 votos y 1 escaño, y posteriormente iniciamos otro partido en el mismo objeto que el anterior para
//comprobar que se actualizan las siglas y los votos y escaños vuelven a 0
void pruebasIniciarYVer(Partido &p, string siglas);

//Prueba para comprobar que al incrementar votos de un partido estos se actualizan correctamente.
//Prueba1---se incrementan 100, el resultado tiene que ser votos=100
//Prueba2---se incrementan 25 mas al mismo partido, el resultado tiene que ser votos=125(100+25)
//Prueba3---se incrementan 0 al mismo partido, el resultado tiene que ser el mismo que en la prueba2
void pruebasIncrementarVotos(Partido &p, int cantidad);

//Prueba para comprobar que al incrementar escaños de un partido estos se actualizan correctamente.
//Prueba1---se incrementan escaños 1 vez, el resultado tiene que ser escaños=1
//Prueba2---se incrementan escaños 2 veces mas, el resultado tiene que ser escaños=3
void pruebasIncrementarEscanos(Partido &p);

//Prueba para comprobar que el cociente se calcula correctamente bajo diferentes circunstancias
//Prueba1---se inicia solo el partido, por lo tanto no tiene votos ni escaños, la operacion seria 0/1 y el cociente=0
//Prueba2---se incrementan 30 votos, por lo tanto los escaños siguen a 0, la operacion sería 30/1 y el cociente=30
//Prueba3---se incrementan escaños 1 vez, por lo tanto la operacion seria 30/2 y el cociente=15
//Prueba4---se incrementan escaños 2 veces mas, por lo tanto la operacion seria 30/4 y el cociente=7.5 (esta prueba se realiza para comprobar que el casting de int a float funciona)
void pruebasCalcularCociente(Partido p);

#endif