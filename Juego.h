#ifndef JUEGO_H
#define JUEGO_H

#include "Grafo.h"
#include "Banda.h"
#include "Lugar.h"
#include "Mision.h"
#include "Especial.h"

/*
Funcionamiento: pide un numero al usuario hasta que este entre minimo y maximo.
Entradas: minimo y maximo (opciones validas)
Salidas: la opcion elegida
*/
int pedirOpcion(int minimo, int maximo);

/*
Funcionamiento: bucle principal del juego. Muestra el menu de cada turno (ver lugares cercanos, viajar,
hacer una tarea, cumplir la mision, ver la banda, salir) hasta que el jugador salga o la banda se acabe.
Entradas: g (grafo), lugares, banda, profesiones, mision
Salidas: ninguna
*/
void jugar(struct Grafo *g, struct Lugar lugares[], struct Banda *banda, struct Profesion profesiones[], struct Mision *mision, struct Especial *especial);

#endif