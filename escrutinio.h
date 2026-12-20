#ifndef ESCRUTINIO_H
#define ESCRUTINIO_H

#include <string>
#include "partido.h"

using namespace std;


const int MAX_PARTIDOS = 20;
typedef Partido VPartido[MAX_PARTIDOS];

struct Escrutinio{
    VPartido partidos;
    int ocupadas;
    int escanos;
    float barrera;
    int censo;
    int blancos;
    int nulos;
};

//PRE: { }
//POST: { Deja el escrutinio vacio (e.ocupadas == 0, e.escanos == 0, 
//        e.barrera == 0.0, e.censo == 0, e.blancos == 0,e.nulos == 0) }
//Complejidad: O(1)
void iniciar(Escrutinio &e);

//PRE: {escanos >= 1, 0 <= barrera <= 100, censo >= 0 }
// POST: {Guarda en e los escaños, la barrera electoral y el censo indicados }
// Complejidad: O(1)
void configurar(Escrutinio &e, int escanos, float barrera, int censo);

// PRE: { votos >= 0}
// POST: { Incrementar e.blancos en la cantidad de 'votos'}
// Complejidad: O(1)
void sumarBlancos(Escrutinio &e, int votos);

// PRE: { votos >= 0}
// POST: { Incrementar e.nulos en la cantidad de 'votos'}
// Complejidad: O(1)
void sumarNulos(Escrutinio &e, int votos);

//PRE:  { votos >= 0, siglas != "", y (el partido ya existe en e o e.ocupadas < MAX_PARTIDOS) }
//POST: { Si existe un partido con esas siglas en e, le suma 'votos'.
//        Si no existe, lo inserta en la primera posición libre con esos 'votos'
//        e incrementa e.ocupadas en 1 }
//Complejidad: O(n), siendo n = e.ocupadas

void sumarVotosPartido(Escrutinio &e, string siglas, int votos);

//PRE: { }
//POST: { Devuelve el número de partidos registrados en el escrutinio (e.ocupadas) }
//Complejidad: O(1)
int numPartidos(Escrutinio e);

//PRE: { 0 <= i < e.ocupadas }
//POST: { Devuelve el partido almacenado en la posición i del vector }
//Complejidad: O(1)
Partido obtenerPartido(Escrutinio e, int i);

//PRE: { }
//POST: { Devuelve el número de escaños a repartir (e.escanos) }
//Complejidad: O(1)
int obtenerEscanos(Escrutinio e);

//PRE: { }
//POST: { Devuelve el porcentaje de la barrera electoral (e.barrera) }
//Complejidad: O(1)
float obtenerBarrera(Escrutinio e);

//PRE: { }
//POST: { Devuelve el censo total (e.censo) }
//Complejidad: O(1)
int obtenerCenso(Escrutinio e);

//PRE: { }
//POST: { Devuelve el total de votos en blanco (e.blancos) }
//Complejidad: O(1)
int obtenerBlancos(Escrutinio e);

//PRE: { }
//POST: { Devuelve el total de votos nulos (e.nulos) }
//Complejidad: O(1)
int obtenerNulos(Escrutinio e);

//PRE: { }
//POST: { Devuelve la suma de los votos de todos los partidos más los votos en blanco }
//Complejidad: O(n), siendo n = e.ocupadas
int votosValidos(Escrutinio e);

//PRE: { }
//POST: { Devuelve la suma de los votos válidos más los votos nulos }
//Complejidad: O(n), siendo n = e.ocupadas
int votosEmitidos(Escrutinio e);

//PRE: { e.censo > 0 }
//POST: { Devuelve el porcentaje de participación: (votosEmitidos(e) * 100.0) / e.censo }
//Complejidad: O(n), siendo n = e.ocupadas
float participacion(Escrutinio e);

//PRE: { siglas != "", votosValidos(e) > 0 }
//POST: { Devuelve el porcentaje de votos válidos obtenido por el partido con esas siglas.
//        Si el partido no existe en el escrutinio, devuelve 0.0 }
//Complejidad: O(n), siendo n = e.ocupadas
float porcentajePartido(Escrutinio e, string siglas);

//PRE: { }
//POST: { Devuelve el entero superior (ceil) de los votos mínimos que supone la
//        barrera electoral: ceil((votosValidos(e) * e.barrera) / 100.0) }
//Complejidad: O(n), siendo n = e.ocupadas
int votosBarrera(Escrutinio e);

//PRE: { }
//POST: { Ordena los partidos de e de mayor a menor número de votos:
//        para todo i en [0, e.ocupadas - 2], votos(e.partidos[i]) >= votos(e.partidos[i+1]).
//        En caso de empate a votos, el criterio de desempate queda pendiente
//        de confirmación en el foro}
//Complejidad: O(n^2), siendo n = e.ocupadas
void ordenarPorVotos(Escrutinio &e);

//PRE: { 0 <= i < e.ocupadas }
//POST: { Sustituye el partido almacenado en la posición i por el partido p }
//Complejidad: O(1)
void modificarPartido(Escrutinio &e, int i, Partido p);

//PRE: { nombreFichero != ""}
//POST: { Carga e con el contenido del fichero (lo que tenia antes se pierde) y la funcion devuelve true,
//          Si el fichero no se abre e se queda como estaba y devuelve false}
//Complejidad: O(L * n), siendo L las líneas del fichero y n el número de partidos distintos (n ≤ MAX_PARTIDOS)
bool cargarFichero(Escrutinio &e, string nombreFichero);  

//PRE: { 0 <= i < e.ocupadas }
//POST: { Devuelve true si los votos del partido en la posición i son mayores o
//        iguales que votosBarrera(e) (equivalente a porcentaje > e.barrera sin
//        errores de redondeo en coma flotante); devuelve false en caso contrario }
//Complejidad: O(n), siendo n = e.ocupadas (llama a votosBarrera)
bool superaBarrera(Escrutinio e, int i);

// PRE = { e está configurado correctamente y nombreFichero es un nombre válido de fichero de salida }
// POST = { genera el fichero de texto nomFichero con la información formateada del resumen del escrutinio }
// COMPLEJIDAD = O(n^2) debido a la ordenación previa de los n partidos, seguida de un volcado O(n)
bool generarResumen(Escrutinio e, string nombreFichero);

//PRE: { }
//POST: { Ordena los partidos de e de mayor a menor numero de votos y copia en
//        'filtrados' unicamente aquellos que superan la barrera electoral,
//        guardando en 'nFiltrados' cuantos han quedado }
//Complejidad: O(n^2), siendo n = e.ocupadas (por la llamada a ordenarPorVotos)
void filtrarPorBarrera(Escrutinio e, VPartido filtrados, int &nFiltrados);

//PRE: { nombreFichero != "" }
//POST: { Filtra los partidos de e por la barrera electoral, ejecuta el reparto
//        de escaños mediante el metodo D'Hondt, genera el fichero reparto.txt
//        con la asignacion paso a paso y la composicion final (con 2 decimales),
//        y devuelve true si se abrio y escribio correctamente; false en caso contrario }
//Complejidad: O(n^2 + N * n), siendo n = e.ocupadas y N = e.escanos
bool generarReparto(Escrutinio e, string nombreFichero);

#endif