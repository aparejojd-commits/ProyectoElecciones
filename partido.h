#ifndef PARTIDO_H
#define PARTIDO_H

#include <string>
using namespace std;

struct Partido
{
    string siglas;
    int votos;
    int escanos;
};

// PRE = {}
// POST = {Inicializa el partido p, con sus atributos(siglas, votos y escaños a 0)}
// COMPL = { O(1) }
void iniciar(Partido &p, string siglas);

// PRE = {p tiene que ser un partido inicializado}
// POST = {Devuelve una cadena con las siglas del partido pasado por parámetros}
// COMPL = { O(1) }
string verSiglas(Partido p);

// PRE = {p tiene que ser un partido inicializado}
// POST = {Devuelve un entero con el numero de votos que tiene el partido pasado por parámetros}
// COMPL = { O(1) }
int verVotos(Partido p);

// PRE = {p tiene que ser un partido inicializado}
// POST = {Devuelve un entero con el numero de escaños que tiene el partido pasado por parámetros}
// COMPL = { O(1) }
int verEscanos(Partido p);

// PRE = {p tiene que ser un partido inicializado Y cantidad>0}
// POST = {Incrementa el atributo votos de p la cantidad pasada por parametros (cantidad positiva)}
// COMPL = { O(1) }
void incrementarVotos(Partido &p, int cantidad);

// PRE = {p tiene que ser un partido inicializado}
// POST = {Incrementa en 1 el numero de escaños de p}
// COMPL = { O(1) }
void incrementarEscanos(Partido &p);

// PRE = {p tiene que ser un partido inicializado}
// POST = {Calcula el cociente segun el metodo D'Hondt (número de votos/ (número de escaños+1))}
// COMPL = { O(1) }
float calcularCociente(Partido p);

#endif