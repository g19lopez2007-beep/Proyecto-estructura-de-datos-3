#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include "Grafo.h"

// Distancia de un lugar al que no se puede llegar
#define DISTANCIA_INFINITA 1000000

// Cantidad de lugares cercanos que se muestran
#define LUGARES_VISIBLES 15

/*
Funcionamiento: algoritmo de Dijkstra. Calcula el camino de menor costo de desgaste desde un lugar
a todos los demas. Siempre procesa el lugar pendiente con menor distancia (F = lugares procesados).
Entradas: g (grafo), origen (lugar de partida), distancia (tabla de salida: costo minimo para llegar a
cada lugar, DISTANCIA_INFINITA si no se puede), anterior (tabla de salida: lugar previo en el camino, -1 si no hay)
Salidas: ninguna (llena las tablas distancia y anterior)
*/
void dijkstra(struct Grafo *g, int origen, int distancia[], int anterior[]);

/*
Funcionamiento: imprime el camino de menor costo de origen a destino, lugar por lugar, con el costo total.
Entradas: g (grafo), distancia y anterior (tablas de dijkstra), origen, destino
Salidas: ninguna (imprime en pantalla)
*/
void imprimirCamino(struct Grafo *g, int distancia[], int anterior[], int origen, int destino);

/*
Funcionamiento: elige los lugares con menor distancia desde el origen (sin incluir el origen
ni los lugares a los que no se puede llegar), ordenados del mas cercano al mas lejano.
Entradas: g (grafo), distancia (tabla de dijkstra), origen, cercanos (arreglo de salida), cantidad (cuantos elegir como maximo)
Salidas: cantidad de lugares guardados en cercanos
*/
int lugaresCercanos(struct Grafo *g, int distancia[], int origen, int cercanos[], int cantidad);

#endif