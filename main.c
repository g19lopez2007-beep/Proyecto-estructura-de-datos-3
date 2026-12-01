#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "Grafo.h"
#include "Banda.h"
#include "Lugar.h"
#include "Colores.h"

int main(void) {
    // Prueba provisional de Lugar: se reemplaza cuando exista el menu de inicio
    struct Grafo *mundo;
    struct Lugar lugares[MAX_LUGARES];
    struct Profesion profesiones[CANTIDAD_PROFESIONES];
    struct Banda *banda;
    int elegido = 0;

    srand(time(NULL));

    printf(COLOR_MAGENTA "=========================================================\n");
    printf("   E L   C A L A B O Z O\n");
    printf("   version apoyo mutuo\n");
    printf("=========================================================\n" COLOR_RESET);

    mundo = crearGrafo(100);
    if (mundo == NULL || !cargarNombres(mundo, "datos/lugares")
        || !iniciarLugares(lugares, mundo->cantidad, "datos/actores", "datos/proyectos")
        || !leerProfesiones("datos/profesiones", "datos/tareas", profesiones)) {
        printf(COLOR_ROJO "No se pudo crear el mundo\n" COLOR_RESET);
        return 1;
    }
    banda = crearBanda(profesiones, "datos/personas");

    // Se busca un lugar con actor para probar el ataque
    while (lugares[elegido].ataque == 0) {
        elegido = elegido + 1;
    }
    printf("\nLa banda llega a:\n");
    mostrarLugar(&lugares[elegido], mundo->nombres[elegido]);
    recibirAtaque(&lugares[elegido], banda, profesiones);

    printf("\nLa banda resuelve problemas en el lugar (+20 de bienestar cada vez):\n");
    while (!mejorarBienestar(&lugares[elegido], 20)) {
        printf("  Bienestar: %d\n", lugares[elegido].bienestar);
    }
    printf(COLOR_VERDE "  Lugar liberado!\n" COLOR_RESET);
    mostrarLugar(&lugares[elegido], mundo->nombres[elegido]);

    printf("\n");
    mostrarBanda(banda, profesiones);

    liberarBanda(banda);
    liberarProfesiones(profesiones);
    liberarGrafo(mundo);

    return 0;
}