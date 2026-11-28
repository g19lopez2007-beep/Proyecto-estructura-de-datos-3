#include <stdio.h>
#include <stdlib.h>
#include "Conectividad.h"
#include "Colores.h"

static int lugarAlAzar(struct Grafo *g, int componente[], int id) {
    /*
    Funcionamiento: elige al azar un lugar de la componente indicada.
    Entradas: g (grafo), componente (numero de componente de cada lugar), id (componente buscada)
    Salidas: numero del lugar elegido
    */
    int cantidad = 0;
    int elegido;

    for (int i = 0; i < g->cantidad; i++) {
        if (componente[i] == id) {
            cantidad = cantidad + 1;
        }
    }
    elegido = rand() % cantidad;
    for (int i = 0; i < g->cantidad; i++) {
        if (componente[i] == id) {
            if (elegido == 0) {
                return i;
            }
            elegido = elegido - 1;
        }
    }

    return -1;
}

int contarComponentes(struct Grafo *g, int componente[]) {
    int pila[MAX_LUGARES];
    int tope;
    int actual;
    int total = 0;

    for (int i = 0; i < g->cantidad; i++) {
        componente[i] = -1;
    }

    for (int inicio = 0; inicio < g->cantidad; inicio++) {
        if (componente[inicio] != -1) {
            continue;
        }
        componente[inicio] = total;
        pila[0] = inicio;
        tope = 1;
        while (tope > 0) {
            tope = tope - 1;
            actual = pila[tope];
            for (int vecino = 0; vecino < g->cantidad; vecino++) {
                if (componente[vecino] == -1 && (g->portales[actual][vecino] > 0 || g->portales[vecino][actual] > 0)) {
                    componente[vecino] = total;
                    pila[tope] = vecino;
                    tope = tope + 1;
                }
            }
        }
        total = total + 1;
    }

    return total;
}

int unirComponentes(struct Grafo *g, int componente[], int total) {
    int agregados = 0;
    int a;
    int b;

    for (int c = 1; c < total; c++) {
        a = lugarAlAzar(g, componente, c - 1);
        b = lugarAlAzar(g, componente, c);
        agregarPortal(g, a, b);
        agregarPortal(g, b, a);
        agregados = agregados + 2;
    }

    return agregados;
}

int kruskal(struct Grafo *g) {
    int pesos[MAX_LUGARES][MAX_LUGARES];
    int componente[MAX_LUGARES];
    int aristas = 0;
    int minimo;
    int a;
    int b;
    int vieja;

    // Version no dirigida: el peso de cada par es el del portal mas barato entre los dos
    for (int i = 0; i < g->cantidad; i++) {
        componente[i] = i;
        for (int j = 0; j < g->cantidad; j++) {
            pesos[i][j] = g->portales[i][j];
            if (g->portales[j][i] > 0 && (pesos[i][j] == 0 || g->portales[j][i] < pesos[i][j])) {
                pesos[i][j] = g->portales[j][i];
            }
        }
    }

    while (aristas < g->cantidad - 1) {
        minimo = 0;
        for (int i = 0; i < g->cantidad; i++) {
            for (int j = i + 1; j < g->cantidad; j++) {
                if (pesos[i][j] > 0 && (minimo == 0 || pesos[i][j] < minimo)) {
                    minimo = pesos[i][j];
                    a = i;
                    b = j;
                }
            }
        }
        if (minimo == 0) {
            break; // no quedan aristas
        }
        pesos[a][b] = 0;
        if (componente[a] != componente[b]) {
            vieja = componente[b];
            for (int i = 0; i < g->cantidad; i++) {
                if (componente[i] == vieja) {
                    componente[i] = componente[a];
                }
            }
            aristas = aristas + 1;
        }
    }

    return aristas;
}

void calcularAlcance(struct Grafo *g, int alcanza[MAX_LUGARES][MAX_LUGARES]) {
    for (int i = 0; i < g->cantidad; i++) {
        for (int j = 0; j < g->cantidad; j++) {
            alcanza[i][j] = (i == j || g->portales[i][j] > 0);
        }
    }

    for (int k = 0; k < g->cantidad; k++) {
        for (int i = 0; i < g->cantidad; i++) {
            for (int j = 0; j < g->cantidad; j++) {
                if (alcanza[i][k] && alcanza[k][j]) {
                    alcanza[i][j] = 1;
                }
            }
        }
    }
}

int repararDirecciones(struct Grafo *g) {
    int alcanza[MAX_LUGARES][MAX_LUGARES];
    int agregados = 0;
    int origen;
    int destino;
    int falta = 1;

    while (falta) {
        calcularAlcance(g, alcanza);
        falta = 0;
        origen = 0;
        while (origen < g->cantidad && !falta) {
            destino = 0;
            while (destino < g->cantidad && !falta) {
                if (!alcanza[origen][destino]) {
                    agregarPortal(g, origen, destino);
                    agregados = agregados + 1;
                    falta = 1;
                }
                destino = destino + 1;
            }
            origen = origen + 1;
        }
    }

    return agregados;
}

void asegurarConexion(struct Grafo *g) {
    int componente[MAX_LUGARES];
    int islas;
    int unidos;
    int arbol;
    int reparados;

    islas = contarComponentes(g, componente);
    unidos = unirComponentes(g, componente, islas);
    arbol = kruskal(g);
    reparados = repararDirecciones(g);

    printf("  Componentes encontradas: %d, portales agregados al unirlas: %d\n", islas, unidos);
    if (arbol == g->cantidad - 1) {
        printf(COLOR_VERDE "  Kruskal: arbol de %d aristas, no quedan partes aisladas\n" COLOR_RESET, arbol);
    } else {
        printf(COLOR_ROJO "  Kruskal: arbol de %d aristas (se esperaban %d)\n" COLOR_RESET, arbol, g->cantidad - 1);
    }
    printf("  Warshall: portales agregados para poder volver: %d\n", reparados);
}