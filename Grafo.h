#ifndef GRAFO_H
#define GRAFO_H

#define MAX_LUGARES 200

/*
Peso (costo de desgaste) de un portal. Dijkstra necesita pesos positivos,
por eso el 0 se reserva para decir que no hay portal.
*/
#define PESO_MINIMO 1
#define PESO_MAXIMO 10

// Densidades de portales (el usuario escribe el numero en el menu)
#define DENSIDAD_MUY_DENSA  1
#define DENSIDAD_DENSA      2
#define DENSIDAD_NORMAL     3
#define DENSIDAD_ESCASA     4
#define DENSIDAD_MUY_ESCASA 5

struct Grafo {
    /*
    Funcionamiento: representa el mundo como un grafo dirigido con pesos, usando una matriz de adyacencia.
    Entrada: cantidad de lugares realmente usados, la matriz de portales y el nombre de cada lugar.
    portales[origen][destino] vale 0 si no hay portal, o el costo de desgaste (1 a 10) si lo hay.
    */
    int cantidad;
    int portales[MAX_LUGARES][MAX_LUGARES];
    char nombres[MAX_LUGARES][50];
};

// CREAR

/*
Funcionamiento: reserva memoria para un grafo con todos los portales en 0 (calloc).
Entradas: cantidad (numero de lugares, de 1 a MAX_LUGARES)
Salidas: puntero al grafo creado, o NULL si no hubo memoria
*/
struct Grafo *crearGrafo(int cantidad);

/*
Funcionamiento: lee el archivo de lugares y copia un nombre por linea en el grafo.
Entradas: g (grafo ya creado), archivo (ruta del archivo de lugares)
Salidas: 1 si se leyeron todos los nombres que necesita el grafo, 0 si no
*/
int cargarNombres(struct Grafo *g, char archivo[]);

/*
Funcionamiento: crea portales al azar. Cada par (origen, destino) distintos tiene un portal
con una probabilidad que depende de la densidad, y su peso es un numero al azar entre PESO_MINIMO y PESO_MAXIMO.
Entradas: g (grafo con la matriz en 0), densidad (una de las constantes DENSIDAD_*)
Salidas: ninguna (modifica la matriz del grafo)
*/
void generarPortales(struct Grafo *g, int densidad);

/*
Funcionamiento: crea un portal con peso al azar entre PESO_MINIMO y PESO_MAXIMO.
Entradas: g (grafo), origen y destino (numeros de lugar)
Salidas: ninguna (modifica la matriz del grafo)
*/
void agregarPortal(struct Grafo *g, int origen, int destino);

// CONSULTAR

/*
Funcionamiento: cuenta cuantos portales hay en la matriz.
Entradas: g (grafo)
Salidas: cantidad de portales
*/
int contarPortales(struct Grafo *g);

// LIBERAR

/*
Funcionamiento: libera la memoria del grafo.
Entradas: g (grafo a liberar)
Salidas: ninguna (libera memoria)
*/
void liberarGrafo(struct Grafo *g);

#endif