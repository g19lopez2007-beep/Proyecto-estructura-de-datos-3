#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "Grafo.h"
#include "Conectividad.h"
#include "Colores.h"

int main(void) {
    // Prueba provisional de Grafo y Conectividad: se reemplaza cuando exista el menu de inicio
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
        printf(COLOR_CYAN "%s" COLOR_RESET ": %d portales al azar\n", nombresDensidad[i], contarPortales(mundo));
        asegurarConexion(mundo);
        printf("  Portales finales: " COLOR_AMARILLO "%d" COLOR_RESET "\n", contarPortales(mundo));
        liberarGrafo(mundo);
    }

    return 0;
}