#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "Grafo.h"
#include "Conectividad.h"
#include "Banda.h"
#include "Lugar.h"
#include "Mision.h"
#include "Juego.h"
#include "Colores.h"

int main(void) {
    struct Grafo *mundo;
    struct Lugar lugares[MAX_LUGARES];
    struct Profesion profesiones[CANTIDAD_PROFESIONES];
    struct Banda *banda;
    struct Mision mision = {0};
    int cantidad;
    int densidad;

    srand(time(NULL));

    printf(SEPARADOR "\nCuantos lugares tendra el mundo?\n1. 100\n2. 150\n3. 200\n");
    cantidad = 50 + 50 * pedirOpcion(1, 3);
    printf("\n" SEPARADOR "\nQue tan densos son los portales?\n1. Muy densa\n2. Densa\n3. Normal\n4. Escasa\n5. Muy escasa\n");
    densidad = pedirOpcion(1, 5);

    printf("\n" SEPARADOR "\n");
    printf(COLOR_MAGENTA "=========================================================\n");
    printf("   E L   C A L A B O Z O   (apoyo mutuo)\n");
    printf("=========================================================\n" COLOR_RESET);

    mundo = crearGrafo(cantidad);
    if (mundo == NULL || !cargarNombres(mundo, "datos/lugares")) {
        printf("No se pudo crear el mundo\n");
        return 1;
    }
    generarPortales(mundo, densidad);
    asegurarConexion(mundo);

    if (!leerProfesiones("datos/profesiones", "datos/tareas", profesiones) ||
        !iniciarLugares(lugares, cantidad, "datos/actores", "datos/proyectos")) {
        printf("No se pudieron leer los datos\n");
        liberarGrafo(mundo);
        return 1;
    }
    banda = crearBanda(profesiones, "datos/personas");
    if (banda == NULL) {
        printf("No se pudo crear la banda\n");
        liberarProfesiones(profesiones);
        liberarGrafo(mundo);
        return 1;
    }
    banda->lugarActual = rand() % cantidad;

    jugar(mundo, lugares, banda, profesiones, &mision);

    liberarBanda(banda);
    liberarProfesiones(profesiones);
    liberarGrafo(mundo);
    return 0;
}