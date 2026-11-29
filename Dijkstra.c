#include <stdio.h>
#include "Dijkstra.h"

void dijkstra(struct Grafo *g, int origen, int distancia[], int anterior[]) {
    int procesado[MAX_LUGARES];
    int actual;
    int menor;
    int nueva;

    for (int i = 0; i < g->cantidad; i++) {
        distancia[i] = DISTANCIA_INFINITA;
        anterior[i] = -1;
        procesado[i] = 0;
    }
    distancia[origen] = 0;

    for (int pasos = 0; pasos < g->cantidad; pasos++) {
        // Se escoge el lugar pendiente con menor distancia
        actual = -1;
        menor = DISTANCIA_INFINITA;
        for (int i = 0; i < g->cantidad; i++) {
            if (!procesado[i] && distancia[i] < menor) {
                menor = distancia[i];
                actual = i;
            }
        }
        if (actual == -1) {
            break; // los que quedan no se pueden alcanzar
        }
        procesado[actual] = 1;

        // Se recalcula la distancia pasando por el lugar actual
        for (int destino = 0; destino < g->cantidad; destino++) {
            if (g->portales[actual][destino] > 0) {
                nueva = distancia[actual] + g->portales[actual][destino];
                if (nueva < distancia[destino]) {
                    distancia[destino] = nueva;
                    anterior[destino] = actual;
                }
            }
        }
    }
}

void imprimirCamino(struct Grafo *g, int distancia[], int anterior[], int origen, int destino) {
    int ruta[MAX_LUGARES];
    int largo = 0;
    int actual = destino;

    if (distancia[destino] == DISTANCIA_INFINITA) {
        printf("No hay camino de %s a %s\n", g->nombres[origen], g->nombres[destino]);
        return;
    }

    // El camino se recorre de atras hacia adelante y luego se imprime al reves
    while (actual != -1) {
        ruta[largo] = actual;
        largo = largo + 1;
        actual = anterior[actual];
    }

    for (int i = largo - 1; i >= 0; i--) {
        printf("%s", g->nombres[ruta[i]]);
        if (i > 0) {
            printf(" -> ");
        }
    }
    printf(" (desgaste total: %d)\n", distancia[destino]);
}

int lugaresCercanos(struct Grafo *g, int distancia[], int origen, int cercanos[], int cantidad) {
    int elegido[MAX_LUGARES] = {0};
    int encontrados = 0;
    int mejor;

    elegido[origen] = 1;

    while (encontrados < cantidad) {
        mejor = -1;
        for (int i = 0; i < g->cantidad; i++) {
            if (!elegido[i] && distancia[i] < DISTANCIA_INFINITA && (mejor == -1 || distancia[i] < distancia[mejor])) {
                mejor = i;
            }
        }
        if (mejor == -1) {
            break; // no quedan lugares alcanzables
        }
        elegido[mejor] = 1;
        cercanos[encontrados] = mejor;
        encontrados = encontrados + 1;
    }

    return encontrados;
}