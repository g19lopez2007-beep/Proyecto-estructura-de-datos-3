#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "Grafo.h"
#include "Colores.h"

int main(void) {
    // Prueba provisional de Grafo: se reemplaza cuando exista el menu de inicio
    struct Grafo *mundo;
    int densidades[5] = {DENSIDAD_MUY_DENSA, DENSIDAD_DENSA, DENSIDAD_NORMAL, DENSIDAD_ESCASA, DENSIDAD_MUY_ESCASA};
    char *nombresDensidad[5] = {"Muy densa", "Densa", "Normal", "Escasa", "Muy escasa"};

    srand(time(NULL));

    printf(COLOR_MAGENTA "=========================================================\n");
    printf("   E L   C A L A B O Z O\n");
    printf("   version apoyo mutuo\n");
    printf("=========================================================\n" COLOR_RESET);

    for (int i = 0; i < 5; i++) {
        mundo = crearGrafo(200);
        if (mundo == NULL || !cargarNombres(mundo, "datos/lugares")) {
            printf(COLOR_ROJO "No se pudo crear el mundo\n" COLOR_RESET);
            return 1;
        }
        generarPortales(mundo, densidades[i]);
        printf(COLOR_CYAN "%-12s" COLOR_RESET, nombresDensidad[i]);
        printf(" %d lugares, " COLOR_AMARILLO "%d portales" COLOR_RESET " (de %s a %s)\n",
               mundo->cantidad, contarPortales(mundo),
               mundo->nombres[0], mundo->nombres[mundo->cantidad - 1]);
        liberarGrafo(mundo);
    }

    printf(COLOR_VERDE "Mundos generados con exito\n" COLOR_RESET);

    return 0;
}