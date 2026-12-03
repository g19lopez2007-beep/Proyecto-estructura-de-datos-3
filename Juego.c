#include <stdio.h>
#include <stdlib.h>
#include "Juego.h"
#include "Dijkstra.h"
#include "Colores.h"
#include "Guardado.h"

int pedirOpcion(int minimo, int maximo) {
    int opcion;
    int resultado;

    while (1) {
        printf("> ");
        resultado = scanf("%d", &opcion);
        if (resultado == EOF) {
            printf("\nFin de la entrada, se cierra el juego\n");
            exit(0);
        }
        if (resultado != 1) {
            while (getchar() != '\n') {
            }
        } else if (opcion >= minimo && opcion <= maximo) {
            return opcion;
        }
        printf("Opcion invalida, elija de %d a %d\n", minimo, maximo);
    }
}

static void mostrarCercanos(struct Grafo *g, struct Lugar lugares[], struct Mision *mision, int cercanos[], int cantidad, int distancia[]) {
    printf(SEPARADOR "\n" COLOR_CYAN "Lugares cercanos\n" COLOR_RESET);
    for (int i = 0; i < cantidad; i++) {
        printf("%2d. %-20s costo %3d | bienestar %3d", i + 1, g->nombres[cercanos[i]], distancia[cercanos[i]], lugares[cercanos[i]].bienestar);
        if (lugares[cercanos[i]].ataque > 0) {
            printf(COLOR_ROJO " [enemigo]" COLOR_RESET);
        }
        if (lugares[cercanos[i]].proyecto[0] != '\0') {
            printf(COLOR_AMARILLO " [proyecto]" COLOR_RESET);
        }
        if (mision->activa && mision->lugar == cercanos[i]) {
            printf(COLOR_MAGENTA " [mision]" COLOR_RESET);
        }
        printf("\n");
    }
}

// Recorre el camino portal por portal: cada portal desgasta a la banda con su peso
static void recorrerCamino(struct Grafo *g, int anterior[], int origen, int destino, struct Banda *banda, struct Profesion profesiones[]) {
    int camino[MAX_LUGARES];
    int largo = 0;
    int actual = destino;

    while (actual != origen) {
        camino[largo] = actual;
        largo = largo + 1;
        actual = anterior[actual];
    }
    camino[largo] = origen;

    for (int i = largo; i > 0 && banda->cantidad > 0; i--) {
        printf("  %s -> %s (peso %d)\n", g->nombres[camino[i]], g->nombres[camino[i - 1]], g->portales[camino[i]][camino[i - 1]]);
        aplicarDesgaste(banda, g->portales[camino[i]][camino[i - 1]], profesiones);
    }
}

static void ofrecerPersona(struct Banda *banda, struct Profesion profesiones[]) {
    struct Persona *persona;

    if (banda->cantidad > TAMANO_BANDA || rand() % 100 >= PROBABILIDAD_TEMPORAL) {
        return;
    }
    persona = crearTemporal(banda, profesiones, ARCHIVO_PERSONAS);
    if (persona == NULL) {
        return;
    }

    printf(SEPARADOR "\n");
    printf(COLOR_MAGENTA "%s, %s, quiere acompañar a la banda por %d turnos.\n" COLOR_RESET, persona->nombre, profesiones[persona->profesion].nombre, TURNOS_TEMPORAL);
    printf("1. Aceptar\n2. Rechazar\n");
    if (pedirOpcion(1, 2) == 1) {
        agregarPersona(banda, persona);
    } else {
        liberarPersona(persona);
    }
}

static void viajar(struct Grafo *g, struct Lugar lugares[], struct Banda *banda, struct Profesion profesiones[], int cercanos[], int cantidad, int distancia[], int anterior[]) {
    int elegido;

    printf("A cual lugar viaja? (0 para cancelar)\n");
    elegido = pedirOpcion(0, cantidad);
    if (elegido == 0) {
        return;
    }
    elegido = cercanos[elegido - 1];

    imprimirCamino(g, distancia, anterior, banda->lugarActual, elegido);
    printf(COLOR_AMARILLO "Cada persona perdera %d de salud fisica y %d de mental o mas (cada portal pierde la mitad en mental). Puede haber muertes.\n" COLOR_RESET, distancia[elegido], distancia[elegido] / 2);
    printf("1. Viajar\n2. Cancelar\n");
    if (pedirOpcion(1, 2) == 2) {
        return;
    }

    recorrerCamino(g, anterior, banda->lugarActual, elegido, banda, profesiones);
    if (banda->cantidad == 0) {
        return;
    }
    banda->lugarActual = elegido;
    banda->turno = banda->turno + 1;
    printf(COLOR_VERDE "La banda llego a %s\n" COLOR_RESET, g->nombres[elegido]);
    recibirAtaque(&lugares[elegido], banda, profesiones);
    if (banda->cantidad > 0) {
        pasarTurno(banda, profesiones);
        avanzarProyectos(lugares, g->cantidad);
        ofrecerPersona(banda, profesiones);
    }
}

static void hacerTarea(struct Lugar *lugar, struct Banda *banda, struct Profesion profesiones[]) {
    struct Persona *persona;
    struct Tarea *tarea;
    int numero = 0;
    int elegida;
    int efecto;

    printf(SEPARADOR "\n");
    persona = banda->miembros;
    while (persona != NULL) {
        tarea = persona->tareas;
        while (tarea != NULL) {
            numero = numero + 1;
            printf("%d. %s: %s\n", numero, persona->nombre, tarea->nombre);
            tarea = tarea->siguiente;
        }
        persona = persona->siguiente;
    }
    printf("Cual tarea hace? (0 para cancelar)\n");
    elegida = pedirOpcion(0, numero);
    if (elegida == 0) {
        return;
    }

    persona = banda->miembros;
    tarea = persona->tareas;
    for (int i = 1; i < elegida; i++) {
        tarea = tarea->siguiente;
        while (tarea == NULL) {
            persona = persona->siguiente;
            tarea = persona->tareas;
        }
    }

    printf(COLOR_VERDE "%s hace: %s\n" COLOR_RESET, persona->nombre, tarea->nombre);
    if (tarea->tipo == 'F') {
        recuperarBanda(banda, tarea->efecto, 0);
    } else if (tarea->tipo == 'M') {
        recuperarBanda(banda, 0, tarea->efecto);
    } else {
        efecto = tarea->efecto;
        aplicarDesgaste(banda, tarea->costo, profesiones);
        if (mejorarBienestar(lugar, efecto)) {
            printf(COLOR_VERDE "El lugar quedo liberado!\n" COLOR_RESET);
        }
    }
}

void jugar(struct Grafo *g, struct Lugar lugares[], struct Banda *banda, struct Profesion profesiones[], struct Mision *mision, struct Especial *especial) {
    int distancia[MAX_LUGARES];
    int anterior[MAX_LUGARES];
    int cercanos[LUGARES_VISIBLES];
    int cantidad;
    int opcion = 0;

    while (opcion != 8 && banda->cantidad > 0) {
        if (!mision->activa) {
            crearMision(mision, g, banda);
        }
        if (!especial->activa) {
            crearEspecial(especial, g, lugares, banda);
        }
        dijkstra(g, banda->lugarActual, distancia, anterior);
        cantidad = lugaresCercanos(g, distancia, banda->lugarActual, cercanos, LUGARES_VISIBLES);

        printf("\n" SEPARADOR "\n");
        mostrarLugar(&lugares[banda->lugarActual], g->nombres[banda->lugarActual]);
        mostrarMision(mision, g, profesiones);
        printf("1. Ver lugares cercanos\n2. Viajar\n3. Hacer una tarea\n4. Cumplir la mision\n5. Misiones especiales\n6. Ver la banda\n7. Guardar partida\n8. Salir\n");
        opcion = pedirOpcion(1, 8);

        if (opcion == 1) {
            mostrarCercanos(g, lugares, mision, cercanos, cantidad, distancia);
        } else if (opcion == 2) {
            mostrarCercanos(g, lugares, mision, cercanos, cantidad, distancia);
            viajar(g, lugares, banda, profesiones, cercanos, cantidad, distancia, anterior);
        } else if (opcion == 3) {
            hacerTarea(&lugares[banda->lugarActual], banda, profesiones);
        } else if (opcion == 4) {
            cumplirMision(mision, banda, lugares, profesiones);
        } else if (opcion == 5) {
            mostrarEspecial(especial, g, lugares, banda);
        } else if (opcion == 6) {
            mostrarBanda(banda, profesiones);
        } else if (opcion == 7) {
            if (guardarPartida(ARCHIVO_PARTIDA, g, lugares, banda, mision, especial)) {
                printf(COLOR_VERDE "Partida guardada\n" COLOR_RESET);
            } else {
                printf(COLOR_ROJO "No se pudo guardar la partida\n" COLOR_RESET);
            }
        }
        revisarEspecial(especial, lugares, g, banda);
    }

    if (banda->cantidad == 0) {
        printf(COLOR_ROJO "La banda se disolvio. Fin del juego.\n" COLOR_RESET);
    }
}