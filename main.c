#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "Grafo.h"
#include "Conectividad.h"
#include "Banda.h"
#include "Lugar.h"
#include "Mision.h"
#include "Juego.h"
#include "Guardado.h"
#include "Colores.h"
#include "Especial.h"
#include "Mision.h"

int main(void) {
    struct Grafo *mundo = NULL;
    struct Lugar lugares[MAX_LUGARES];
    struct Profesion profesiones[CANTIDAD_PROFESIONES] = {0};
    struct Banda *banda = NULL;
    struct Mision mision = {0};
    struct Especial especial = {0};
    int nueva;
    int cantidad = 0;
    int densidad = 0;
    int bien;

    srand(time(NULL));

    printf(SEPARADOR "\n1. Juego nuevo\n2. Cargar partida\n");
    nueva = (pedirOpcion(1, 2) == 1);
    if (nueva) {
        printf("\n" SEPARADOR "\nCuantos lugares tendra el mundo?\n1. 100\n2. 150\n3. 200\n");
        cantidad = 50 + 50 * pedirOpcion(1, 3);
        printf("\n" SEPARADOR "\nQue tan densos son los portales?\n1. Muy densa\n2. Densa\n3. Normal\n4. Escasa\n5. Muy escasa\n");
        densidad = pedirOpcion(1, 5);
    }

    printf("\n" SEPARADOR "\n");
    printf(COLOR_MAGENTA "=========================================================\n");
    printf("   E L   C A L A B O Z O   (apoyo mutuo)\n");
    printf("=========================================================\n" COLOR_RESET);

    bien = leerProfesiones("datos/profesiones", "datos/tareas", profesiones);
    if (bien && nueva) {
        mundo = crearGrafo(cantidad);
        bien = mundo != NULL && cargarNombres(mundo, "datos/lugares") &&
               iniciarLugares(lugares, cantidad, "datos/actores", "datos/proyectos");
        if (bien) {
            generarPortales(mundo, densidad);
            asegurarConexion(mundo);
            banda = crearBanda(profesiones, ARCHIVO_PERSONAS);
            bien = banda != NULL;
        }
        if (bien) {
            banda->lugarActual = rand() % cantidad;
        }
    } else if (bien) {
        mundo = cargarPartida(ARCHIVO_PARTIDA, lugares, &banda, &mision, &especial);
        bien = mundo != NULL;
    }

    if (bien) {
        jugar(mundo, lugares, banda, profesiones, &mision, &especial);
    } else {
        printf("No se pudo iniciar el juego\n");
    }

    if (banda != NULL) {
        liberarBanda(banda);
    }
    liberarProfesiones(profesiones);
    if (mundo != NULL) {
        liberarGrafo(mundo);
    }
    return 0;
}