#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "Grafo.h"

int main(void) {
    // Prueba provisional de Grafo: se reemplaza cuando exista el menu de inicio
    struct Grafo *mundo;
    int densidades[5] = {DENSIDAD_MUY_DENSA, DENSIDAD_DENSA, DENSIDAD_NORMAL, DENSIDAD_ESCASA, DENSIDAD_MUY_ESCASA};

    srand(time(NULL));

    for (int i = 0; i < 5; i++) {
        mundo = crearGrafo(200);
        if (mundo == NULL || !cargarNombres(mundo, "datos/lugares")) {
            printf("No se pudo crear el mundo\n");
            return 1;
        }
        generarPortales(mundo, densidades[i]);
        printf("Densidad %d: %d lugares, %d portales (primer lugar: %s, ultimo: %s)\n",
               densidades[i], mundo->cantidad, contarPortales(mundo),
               mundo->nombres[0], mundo->nombres[mundo->cantidad - 1]);
        liberarGrafo(mundo);
    }

    return 0;
}