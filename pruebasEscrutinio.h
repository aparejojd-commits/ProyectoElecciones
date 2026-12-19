#ifndef PRUEBASESCRUTINIO_H
#define PRUEBASESCRUTINIO_H

#include <string>
#include "escrutinio.h"
using namespace std;

//Prueba para comprobar que al iniciar un escrutinio todos sus contadores y campos se inicializan a 0
//Prueba1---Se inicia el escrutinio y se comprueba que ocupadas, escanos, barrera, censo, blancos y nulos valen 0
//Prueba2---Se modifican escanos, barrera, censo, blancos, nulos y se añade un partido; despues se vuelve a iniciar para comprobar que todo se resetea a 0
void pruebasIniciarEscrutinio(Escrutinio &e);

//Prueba para comprobar que configurar guarda correctamente los escanos, la barrera electoral y el censo
//Prueba1---Se configura con escanos=4, barrera=3.0 y censo=1500 y se comprueba con los obtener que los valores coinciden
void pruebasConfigurar(Escrutinio &e);

//Prueba para comprobar la suma de votos en blanco y votos nulos
//Prueba1---Se suman 10 blancos y 5 nulos; se comprueba que blancos=10 y nulos=5
//Prueba2---Se suman 2 blancos y 15 nulos mas; se comprueba que acumulan correctamente (blancos=12, nulos=20)
//Prueba3---Se suman 0 blancos y 0 nulos; se comprueba que los valores no cambian
void pruebasBlancosYNulos(Escrutinio &e);

//Prueba para comprobar que sumarVotosPartido inserta partidos nuevos y acumula votos en los existentes
//Prueba1---Se añade el partido "PAAA" con 50 votos; numPartidos debe ser 1 y sus votos 50
//Prueba2---Se añaden 30 votos mas a "PAAA"; numPartidos debe seguir siendo 1 y sus votos 80 (no se duplica)
//Prueba3---Se añade un partido nuevo "PBBB" con 120 votos; numPartidos debe ser 2 y sus votos 120
//Prueba4---Se añaden 0 votos a "PBBB"; sus votos deben seguir siendo 120
void pruebasSumarVotosPartido(Escrutinio &e);

//Prueba para comprobar el calculo de votosValidos, votosEmitidos y participacion
//Prueba1---Con "PAAA"=400, "PBBB"=500, blancos=100, nulos=200 y censo=2000:
//          votosValidos debe ser 1000, votosEmitidos 1200 y participacion 60.0
void pruebasTotalesYParticipacion(Escrutinio &e);

//Prueba para comprobar el porcentaje de un partido sobre votos validos y el caso de partido inexistente
//Prueba1---Con "PAAA"=400, "PBBB"=500 y blancos=100 (validos=1000), el porcentaje de "PAAA" debe ser 40.0
//Prueba2---Se pide el porcentaje de "PZZZ" (no existe) y debe devolver 0.0
void pruebasPorcentajePartido(Escrutinio &e);

//Prueba para comprobar votosBarrera (con redondeo hacia arriba ceil) y superaBarrera (limite exacto)
//Prueba1---Con votosValidos=994 y barrera=3.0, (994*3.0)/100 = 29.82 -> votosBarrera debe devolver 30
//Prueba2---Partido "PCCC" con 30 votos (justo en el limite) -> superaBarrera debe devolver true
//Prueba3---Partido "PDDD" con 29 votos (por debajo del limite) -> superaBarrera debe devolver false
void pruebasBarrera(Escrutinio &e);

//Prueba para comprobar que ordenarPorVotos ordena los partidos de mayor a menor numero de votos
//Prueba1---Se insertan desordenados: "PDDD"=130, "PBBB"=420, "PAAA"=52, "PEEE"=350
//          Tras ordenarPorVotos, el orden debe ser: PBBB, PEEE, PDDD, PAAA
void pruebasOrdenarPorVotos(Escrutinio &e);

//Prueba para comprobar modificarPartido
//Prueba1---Se inicia con "PAAA" (100 votos), se obtiene en una variable auxiliar, se le incrementa 1 escaño
//          y se guarda con modificarPartido en la posicion 0; al volver a obtenerlo sus escanos deben ser 1
void pruebasModificarPartido(Escrutinio &e);

//Prueba para comprobar cargarFichero con un fichero inexistente
//Prueba1---Se intenta cargar "no_existe.txt"; debe devolver false y no modificar el escrutinio previo
void pruebasCargarFichero(Escrutinio &e);

#endif