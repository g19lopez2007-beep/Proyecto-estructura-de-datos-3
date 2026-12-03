#ifndef ESPECIAL_H
#define ESPECIAL_H

#include "Grafo.h"
#include "Banda.h"
#include "Lugar.h"

// La mejora de una estadistica es un numero al azar entre SUBIDA_MINIMA y SUBIDA_MAXIMA (incluidos)
#define SUBIDA_MINIMA 10
#define SUBIDA_MAXIMA 20

struct Especial {
    /*
    Funcionamiento: la mision especial actual. Es opcional: no cumplirla no afecta el juego,
    pero al cumplirla se mejora la salud maxima de una persona de la banda.
    Entrada: activa (1 si hay una en curso) y lugar (el lugar que hay que liberar: llevar su bienestar al maximo).
    */
    int activa;
    int lugar;
};

/*
Funcionamiento: crea una mision especial: liberar un lugar cercano que tenga un enemigo o un proyecto danino.
Entradas: especial (salida), g, lugares, banda
Salidas: 1 si se pudo crear, 0 si no hay un lugar adecuado cerca (se vuelve a intentar mas adelante)
*/
int crearEspecial(struct Especial *especial, struct Grafo *g, struct Lugar lugares[], struct Banda *banda);

/*
Funcionamiento: muestra la mision especial y el camino de menor costo para llegar al lugar.
Entradas: especial, g, lugares, banda
Salidas: ninguna (imprime en pantalla)
*/
void mostrarEspecial(struct Especial *especial, struct Grafo *g, struct Lugar lugares[], struct Banda *banda);

/*
Funcionamiento: si el lugar de la mision especial ya quedo liberado, la mision se cumple: el jugador elige
una persona y una estadistica (salud fisica o mental), y su maximo sube una cantidad al azar entre
SUBIDA_MINIMA y SUBIDA_MAXIMA (y su salud actual sube lo mismo). Despues la mision deja de estar activa.
Entradas: especial, lugares, g, banda
Salidas: 1 si se cumplio, 0 si no
*/
int revisarEspecial(struct Especial *especial, struct Lugar lugares[], struct Grafo *g, struct Banda *banda);

#endif