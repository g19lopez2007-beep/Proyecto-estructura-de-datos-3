#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "Banda.h"
#include "Colores.h"

int main(void) {
    // Prueba provisional de Banda: se reemplaza cuando exista el menu de inicio
    struct Profesion profesiones[CANTIDAD_PROFESIONES];
    struct Banda *banda;

    srand(time(NULL));

    printf(COLOR_MAGENTA "=========================================================\n");
    printf("   E L   C A L A B O Z O\n");
    printf("   version apoyo mutuo\n");
    printf("=========================================================\n" COLOR_RESET);

    if (!leerProfesiones("datos/profesiones", "datos/tareas", profesiones)) {
        printf(COLOR_ROJO "No se pudieron leer las profesiones\n" COLOR_RESET);
        return 1;
    }
    banda = crearBanda(profesiones, "datos/personas");
    if (banda == NULL) {
        printf(COLOR_ROJO "No se pudo crear la banda\n" COLOR_RESET);
        liberarProfesiones(profesiones);
        return 1;
    }

    mostrarBanda(banda, profesiones);

    printf(COLOR_CYAN "\nUsan portales con desgaste 10, seis veces:\n" COLOR_RESET);
    for (int i = 0; i < 6; i++) {
        aplicarDesgaste(banda, 10, profesiones);
    }
    printf("\n");
    mostrarBanda(banda, profesiones);

    liberarBanda(banda);
    liberarProfesiones(profesiones);

    return 0;
}