#include <stdio.h>
#include <stdlib.h>
#include "Guardado.h"
#include "Colores.h"

static int leer(void *dato, size_t tamano, size_t cantidad, FILE *archivo) {
    return fread(dato, tamano, cantidad, archivo) == cantidad;
}

static int contarTareas(struct Tarea *tarea) {
    int total = 0;

    while (tarea != NULL) {
        total = total + 1;
        tarea = tarea->siguiente;
    }

    return total;
}

int guardarPartida(char archivo[], struct Grafo *g, struct Lugar lugares[], struct Banda *banda, struct Mision *mision, struct Especial *especial) {
    FILE *salida;
    struct Persona *persona;
    struct Tarea *tarea;
    int total;
    int bien;

    salida = fopen(archivo, "wb");
    if (salida == NULL) {
        return 0;
    }

    fwrite(g, sizeof(struct Grafo), 1, salida);
    fwrite(lugares, sizeof(struct Lugar), g->cantidad, salida);
    fwrite(mision, sizeof(struct Mision), 1, salida);
    fwrite(especial, sizeof(struct Especial), 1, salida);
    fwrite(&banda->cantidad, sizeof(int), 1, salida);
    fwrite(&banda->lugarActual, sizeof(int), 1, salida);
    fwrite(&banda->turno, sizeof(int), 1, salida);

    persona = banda->miembros;
    while (persona != NULL) {
        fwrite(persona, sizeof(struct Persona), 1, salida);
        total = contarTareas(persona->tareas);
        fwrite(&total, sizeof(int), 1, salida);
        tarea = persona->tareas;
        while (tarea != NULL) {
            fwrite(tarea, sizeof(struct Tarea), 1, salida);
            tarea = tarea->siguiente;
        }
        persona = persona->siguiente;
    }

    bien = !ferror(salida);
    fclose(salida);

    return bien;
}

struct Grafo *cargarPartida(char archivo[], struct Lugar lugares[], struct Banda **banda, struct Mision *mision, struct Especial *especial) {
    FILE *entrada;
    struct Grafo *g;
    struct Banda *b;
    struct Persona *persona;
    struct Persona *ultima = NULL;
    struct Tarea *tarea;
    struct Tarea *ultimaTarea;
    int total;
    int totalTareas;
    int bien;

    entrada = fopen(archivo, "rb");
    if (entrada == NULL) {
        printf(COLOR_ROJO "No hay una partida guardada\n" COLOR_RESET);
        return NULL;
    }
    g = crearGrafo(1);
    b = calloc(1, sizeof(struct Banda));
    if (g == NULL || b == NULL) {
        free(g);
        free(b);
        fclose(entrada);
        return NULL;
    }

    bien = leer(g, sizeof(struct Grafo), 1, entrada) && g->cantidad >= 1 && g->cantidad <= MAX_LUGARES;
    bien = bien && leer(lugares, sizeof(struct Lugar), g->cantidad, entrada);
    bien = bien && leer(mision, sizeof(struct Mision), 1, entrada);
    bien = bien && leer(especial, sizeof(struct Especial), 1, entrada);
    bien = bien && leer(&total, sizeof(int), 1, entrada) && total >= 1 && total <= TAMANO_BANDA + 1;
    bien = bien && leer(&b->lugarActual, sizeof(int), 1, entrada) && b->lugarActual >= 0 && b->lugarActual < g->cantidad;
    bien = bien && leer(&b->turno, sizeof(int), 1, entrada);

    for (int i = 0; bien && i < total; i++) {
        persona = calloc(1, sizeof(struct Persona));
        if (persona == NULL) {
            bien = 0;
        } else {
            bien = leer(persona, sizeof(struct Persona), 1, entrada) && persona->profesion >= 0 && persona->profesion < CANTIDAD_PROFESIONES;
            persona->siguiente = NULL;
            persona->tareas = NULL;
            if (ultima == NULL) {
                b->miembros = persona;
            } else {
                ultima->siguiente = persona;
            }
            ultima = persona;
            b->cantidad = b->cantidad + 1;
        }

        bien = bien && leer(&totalTareas, sizeof(int), 1, entrada) && totalTareas >= 0 && totalTareas <= MAX_TAREAS_PERSONA;
        ultimaTarea = NULL;
        for (int j = 0; bien && j < totalTareas; j++) {
            tarea = calloc(1, sizeof(struct Tarea));
            if (tarea == NULL) {
                bien = 0;
            } else {
                bien = leer(tarea, sizeof(struct Tarea), 1, entrada);
                tarea->siguiente = NULL;
                if (ultimaTarea == NULL) {
                    persona->tareas = tarea;
                } else {
                    ultimaTarea->siguiente = tarea;
                }
                ultimaTarea = tarea;
            }
        }
    }
    fclose(entrada);

    if (!bien) {
        printf(COLOR_ROJO "La partida guardada está dañada\n" COLOR_RESET);
        liberarBanda(b);
        liberarGrafo(g);
        return NULL;
    }
    *banda = b;

    return g;
}