#include <stdio.h>
#include <stdlib.h>
#include "Especial.h"
#include "Dijkstra.h"
#include "Juego.h"
#include "Colores.h"

int crearEspecial(struct Especial *especial, struct Grafo *g, struct Lugar lugares[], struct Banda *banda) {
    int distancia[MAX_LUGARES];
    int anterior[MAX_LUGARES];
    int cercanos[LUGARES_VISIBLES];
    int candidatos[LUGARES_VISIBLES];
    int cantidad;
    int total = 0;

    dijkstra(g, banda->lugarActual, distancia, anterior);
    cantidad = lugaresCercanos(g, distancia, banda->lugarActual, cercanos, LUGARES_VISIBLES);
    for (int i = 0; i < cantidad; i++) {
        if (lugares[cercanos[i]].ataque > 0 || lugares[cercanos[i]].proyecto[0] != '\0') {
            candidatos[total] = cercanos[i];
            total = total + 1;
        }
    }
    if (total == 0) {
        return 0;
    }

    especial->activa = 1;
    especial->lugar = candidatos[rand() % total];

    return 1;
}

void mostrarEspecial(struct Especial *especial, struct Grafo *g, struct Lugar lugares[], struct Banda *banda) {
    int distancia[MAX_LUGARES];
    int anterior[MAX_LUGARES];

    printf(SEPARADOR "\n" COLOR_MAGENTA "Mision especial" COLOR_RESET " (opcional: al cumplirla una persona mejora)\n");
    if (!especial->activa) {
        printf("Por ahora no hay una mision especial\n");
        return;
    }
    printf("Liberar %s (llevar su bienestar a %d). Ahora esta en %d.\n", g->nombres[especial->lugar], BIENESTAR_MAXIMO, lugares[especial->lugar].bienestar);
    if (banda->lugarActual != especial->lugar) {
        dijkstra(g, banda->lugarActual, distancia, anterior);
        imprimirCamino(g, distancia, anterior, banda->lugarActual, especial->lugar);
    }
}

int revisarEspecial(struct Especial *especial, struct Lugar lugares[], struct Grafo *g, struct Banda *banda) {
    struct Persona *persona;
    int elegida;
    int estadistica;
    int subida;

    if (!especial->activa || lugares[especial->lugar].bienestar < BIENESTAR_MAXIMO) {
        return 0;
    }

    printf(SEPARADOR "\n" COLOR_VERDE "Mision especial cumplida: %s quedo liberado!\n" COLOR_RESET, g->nombres[especial->lugar]);
    printf("A cual persona quiere mejorar?\n");
    persona = banda->miembros;
    for (int i = 1; persona != NULL; i++) {
        printf("%d. %s\n", i, persona->nombre);
        persona = persona->siguiente;
    }
    elegida = pedirOpcion(1, banda->cantidad);
    persona = banda->miembros;
    for (int i = 1; i < elegida; i++) {
        persona = persona->siguiente;
    }

    printf("Que estadistica sube?\n1. Salud fisica\n2. Salud mental\n");
    estadistica = pedirOpcion(1, 2);
    subida = SUBIDA_MINIMA + rand() % (SUBIDA_MAXIMA - SUBIDA_MINIMA + 1);
    if (estadistica == 1) {
        persona->maxFisica = persona->maxFisica + subida;
        persona->saludFisica = persona->saludFisica + subida;
        printf(COLOR_VERDE "%s: salud fisica maxima +%d (ahora %d)\n" COLOR_RESET, persona->nombre, subida, persona->maxFisica);
    } else {
        persona->maxMental = persona->maxMental + subida;
        persona->saludMental = persona->saludMental + subida;
        printf(COLOR_VERDE "%s: salud mental maxima +%d (ahora %d)\n" COLOR_RESET, persona->nombre, subida, persona->maxMental);
    }
    especial->activa = 0;

    return 1;
}