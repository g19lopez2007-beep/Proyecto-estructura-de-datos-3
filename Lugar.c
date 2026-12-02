#include <stdio.h>
#include <stdlib.h>
#include "Lugar.h"
#include "Colores.h"

int iniciarLugares(struct Lugar lugares[], int cantidad, char archivoActores[], char archivoProyectos[]) {
    for (int i = 0; i < cantidad; i++) {
        lugares[i].bienestar = 20 + 10 * (rand() % 7);
        lugares[i].ataque = 0;
        lugares[i].actor[0] = '\0';
        lugares[i].proyecto[0] = '\0';

        if (rand() % 100 < 50) {
            if (!nombreAlAzar(archivoActores, lugares[i].actor)) {
                return 0;
            }
            lugares[i].ataque = 10 * (1 + rand() % 2);
        }
        if (rand() % 100 < 40) {
            if (!nombreAlAzar(archivoProyectos, lugares[i].proyecto)) {
                return 0;
            }
        }
    }

    return 1;
}

void mostrarLugar(struct Lugar *lugar, char nombre[]) {
    printf("Lugar: " COLOR_CYAN "%s" COLOR_RESET " | Bienestar del lugar: %d/%d\n", nombre, lugar->bienestar, BIENESTAR_MAXIMO);
    if (lugar->ataque > 0) {
        printf("  Enemigo (ataca al llegar): " COLOR_ROJO "%s" COLOR_RESET " (desgaste %d)\n", lugar->actor, lugar->ataque);
    }
    if (lugar->proyecto[0] != '\0') {
        printf("  Proyecto dañino: " COLOR_AMARILLO "%s" COLOR_RESET "\n", lugar->proyecto);
    }
    if (lugar->ataque == 0 && lugar->proyecto[0] == '\0') {
        printf("  Un lugar tranquilo\n");
    }
}

void recibirAtaque(struct Lugar *lugar, struct Banda *banda, struct Profesion profesiones[]) {
    if (lugar->ataque > 0) {
        printf(COLOR_ROJO "%s ataca a la banda (desgaste %d)\n" COLOR_RESET, lugar->actor, lugar->ataque);
        aplicarDesgaste(banda, lugar->ataque, profesiones);
    }
}

int mejorarBienestar(struct Lugar *lugar, int puntos) {
    lugar->bienestar = lugar->bienestar + puntos;
    if (lugar->bienestar >= BIENESTAR_MAXIMO) {
        lugar->bienestar = BIENESTAR_MAXIMO;
        lugar->ataque = 0;
        lugar->actor[0] = '\0';
        lugar->proyecto[0] = '\0';
        return 1;
    }

    return 0;
}

void avanzarProyectos(struct Lugar lugares[], int cantidad) {
    for (int i = 0; i < cantidad; i++) {
        if (lugares[i].proyecto[0] != '\0') {
            lugares[i].bienestar = lugares[i].bienestar - BIENESTAR_PROYECTO;
            if (lugares[i].bienestar < 0) {
                lugares[i].bienestar = 0;
            }
        }
    }
}