#ifndef MISION_H
#define MISION_H

#include "Grafo.h"
#include "Banda.h"
#include "Lugar.h"

#define CURACION_MISION 10

struct Mision {
    /*
    Funcionamiento: una mision es una tarea de una profesion que se debe hacer en un lugar destino.
    Entrada: activa (1 si esta en curso), lugar (destino), profesion (la que se necesita en la banda),
    tarea (nombre), efecto (bienestar que sube la tarea) y costo (esfuerzo de la persona).
    */
    int activa;
    int lugar;
    int profesion;
    char tarea[50];
    int efecto;
    int costo;
};

/*
Funcionamiento: crea una mision. El destino es uno de los LUGARES_VISIBLES mas cercanos (Dijkstra) al lugar
de la banda, y la tarea es una tarea de resolver problemas ('P') de un miembro al azar.
Entradas: mision (salida), g (grafo), banda
Salidas: 1 si se pudo crear, 0 si no
*/
int crearMision(struct Mision *mision, struct Grafo *g, struct Banda *banda);

/*
Funcionamiento: muestra la mision, el destino y la profesion que se necesita.
Entradas: mision, g, profesiones
Salidas: ninguna (imprime en pantalla)
*/
void mostrarMision(struct Mision *mision, struct Grafo *g, struct Profesion profesiones[]);

/*
Funcionamiento: intenta cumplir la mision. Necesita que la banda este en el lugar destino y que tenga
un miembro de la profesion. Si se cumple: la banda se desgasta por el costo, el lugar sube el doble del
efecto en bienestar, la banda recupera CURACION_MISION de salud y la mision termina.
Entradas: mision, banda, lugares, profesiones
Salidas: 1 si se cumplio, 0 si no
*/
int cumplirMision(struct Mision *mision, struct Banda *banda, struct Lugar lugares[], struct Profesion profesiones[]);

#endif