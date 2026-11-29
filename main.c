#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "Grafo.h"
#include "Conectividad.h"
#include "Dijkstra.h"
#include "Colores.h"

int main(void) {
    // Prueba provisional de Grafo, Conectividad y Dijkstra: se reemplaza cuando exista el menu de inicio
    struct Grafo *mundo;
    int distancia[MAX_LUGARES];
    int anterior[MAX_LUGARES];
    int cercanos[LUGARES_VISIBLES];
    int cantidad;
    int origen = 0;

    srand(time(NULL));

    printf(COLOR_MAGENTA "=========================================================\n");
    printf("   E L   C A L A B O Z O\n");
    printf("   version apoyo mutuo\n");
    printf("=========================================================\n" COLOR_RESET);

    mundo = crearGrafo(200);
    if (mundo == NULL || !cargarNombres(mundo, "datos/lugares")) {
        printf(COLOR_ROJO "No se pudo crear el mundo\n" COLOR_RESET);
        return 1;
    }
    generarPortales(mundo, DENSIDAD_NORMAL);
    asegurarConexion(mundo);

    dijkstra(mundo, origen, distancia, anterior);
    cantidad = lugaresCercanos(mundo, distancia, origen, cercanos, LUGARES_VISIBLES);

    printf(COLOR_CYAN "\nLos %d lugares mas cercanos a %s:\n" COLOR_RESET, cantidad, mundo->nombres[origen]);
    for (int i = 0; i < cantidad; i++) {
        printf("%2d. %-30s desgaste " COLOR_AMARILLO "%d" COLOR_RESET "\n", i + 1, mundo->nombres[cercanos[i]], distancia[cercanos[i]]);
    }

    printf(COLOR_CYAN "\nCamino mas corto hasta %s:\n" COLOR_RESET, mundo->nombres[mundo->cantidad - 1]);
    imprimirCamino(mundo, distancia, anterior, origen, mundo->cantidad - 1);

    liberarGrafo(mundo);

    return 0;
}