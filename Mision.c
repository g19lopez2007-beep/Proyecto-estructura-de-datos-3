#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Mision.h"
#include "Dijkstra.h"
#include "Colores.h"

static void curarBanda(struct Banda *banda, struct Profesion profesiones[]) {
    struct Persona *persona = banda->miembros;
    int maxFisica;
    int maxMental;

    while (persona != NULL) {
        maxFisica = profesiones[persona->profesion].saludFisica;
        maxMental = profesiones[persona->profesion].saludMental;
        persona->saludFisica = persona->saludFisica + CURACION_MISION;
        persona->saludMental = persona->saludMental + CURACION_MISION;
        if (persona->saludFisica > maxFisica) {
            persona->saludFisica = maxFisica;
        }
        if (persona->saludMental > maxMental) {
            persona->saludMental = maxMental;
        }
        persona = persona->siguiente;
    }
}

int crearMision(struct Mision *mision, struct Grafo *g, struct Banda *banda) {
    int distancia[MAX_LUGARES];
    int anterior[MAX_LUGARES];
    int cercanos[LUGARES_VISIBLES];
    struct Persona *persona = banda->miembros;
    struct Tarea *tarea;
    int cantidad;

    if (persona == NULL) {
        return 0;
    }
    dijkstra(g, banda->lugarActual, distancia, anterior);
    cantidad = lugaresCercanos(g, distancia, banda->lugarActual, cercanos, LUGARES_VISIBLES);
    if (cantidad == 0) {
        return 0;
    }

    for (int i = rand() % banda->cantidad; i > 0; i--) {
        persona = persona->siguiente;
    }
    tarea = persona->tareas;
    while (tarea != NULL && tarea->tipo != 'P') {
        tarea = tarea->siguiente;
    }
    if (tarea == NULL) {
        return 0;
    }

    mision->activa = 1;
    mision->lugar = cercanos[rand() % cantidad];
    mision->profesion = persona->profesion;
    strcpy(mision->tarea, tarea->nombre);
    mision->efecto = tarea->efecto;
    mision->costo = tarea->costo;

    return 1;
}

void mostrarMision(struct Mision *mision, struct Grafo *g, struct Profesion profesiones[]) {
    if (!mision->activa) {
        printf("No hay mision activa\n");
        return;
    }
    printf(COLOR_MAGENTA "Mision: %s en %s" COLOR_RESET " (necesita un/a %s)\n",
           mision->tarea, g->nombres[mision->lugar], profesiones[mision->profesion].nombre);
}

int cumplirMision(struct Mision *mision, struct Banda *banda, struct Lugar lugares[], struct Profesion profesiones[]) {
    struct Persona *persona = banda->miembros;

    if (banda->lugarActual != mision->lugar) {
        printf(COLOR_AMARILLO "La banda no esta en el lugar de la mision\n" COLOR_RESET);
        return 0;
    }
    while (persona != NULL && persona->profesion != mision->profesion) {
        persona = persona->siguiente;
    }
    if (persona == NULL) {
        printf(COLOR_ROJO "Ya no hay un/a %s en la banda\n" COLOR_RESET, profesiones[mision->profesion].nombre);
        return 0;
    }

    printf(COLOR_VERDE "%s hace: %s\n" COLOR_RESET, persona->nombre, mision->tarea);
    aplicarDesgaste(banda, mision->costo, profesiones);
    mejorarBienestar(&lugares[mision->lugar], mision->efecto * 2);
    curarBanda(banda, profesiones);
    mision->activa = 0;
    printf(COLOR_VERDE "Mision cumplida! El lugar mejora y la banda se recupera.\n" COLOR_RESET);

    return 1;
}