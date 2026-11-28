#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Grafo.h"

struct Grafo *crearGrafo(int cantidad) {
    struct Grafo *nuevo;

    nuevo = calloc(1, sizeof(struct Grafo));
    if (nuevo == NULL) {
        return NULL;
    }
    nuevo->cantidad = cantidad;

    return nuevo;
}

int cargarNombres(struct Grafo *g, char archivo[]) {
    FILE *entrada;
    char linea[50];
    int longitud;
    int leidos = 0;

    entrada = fopen(archivo, "r");
    if (entrada == NULL) {
        printf("No se pudo abrir el archivo %s\n", archivo);
        return 0;
    }

    while (leidos < g->cantidad && fgets(linea, sizeof(linea), entrada) != NULL) {
        longitud = strlen(linea);
        if (longitud > 0 && linea[longitud - 1] == '\n') {
            linea[longitud - 1] = '\0';
        }
        strcpy(g->nombres[leidos], linea);
        leidos = leidos + 1;
    }

    fclose(entrada);

    return leidos == g->cantidad;
}

void agregarPortal(struct Grafo *g, int origen, int destino) {
    g->portales[origen][destino] = PESO_MINIMO + rand() % (PESO_MAXIMO - PESO_MINIMO + 1);
}

void generarPortales(struct Grafo *g, int densidad) {
    int probabilidad; // por mil: 300 = 30%, 7 = 0.7%

    if (densidad == DENSIDAD_MUY_DENSA) {
        probabilidad = 300;
    } else if (densidad == DENSIDAD_DENSA) {
        probabilidad = 150;
    } else if (densidad == DENSIDAD_NORMAL) {
        probabilidad = 60;
    } else if (densidad == DENSIDAD_ESCASA) {
        probabilidad = 20;
    } else {
        probabilidad = 7;
    }

    for (int origen = 0; origen < g->cantidad; origen++) {
        for (int destino = 0; destino < g->cantidad; destino++) {
            if (origen != destino && (rand() % 1000) < probabilidad) {
                agregarPortal(g, origen, destino);
            }
        }
    }
}

int contarPortales(struct Grafo *g) {
    int total = 0;

    for (int origen = 0; origen < g->cantidad; origen++) {
        for (int destino = 0; destino < g->cantidad; destino++) {
            if (g->portales[origen][destino] > 0) {
                total = total + 1;
            }
        }
    }

    return total;
}

void liberarGrafo(struct Grafo *g) {
    free(g);
}