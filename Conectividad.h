#ifndef CONECTIVIDAD_H
#define CONECTIVIDAD_H

#include "Grafo.h"

/*
Funcionamiento: recorre el grafo en profundidad (con una pila) viendo los portales como no dirigidos
y marca a que componente conexa pertenece cada lugar.
Entradas: g (grafo), componente (arreglo donde se guarda el numero de componente de cada lugar)
Salidas: cantidad de componentes encontradas
*/
int contarComponentes(struct Grafo *g, int componente[]);

/*
Funcionamiento: une las componentes de una en una con portales de ida y vuelta entre un lugar
al azar de cada una.
Entradas: g (grafo), componente (resultado de contarComponentes), total (cantidad de componentes)
Salidas: cantidad de portales agregados
*/
int unirComponentes(struct Grafo *g, int componente[], int total);

/*
Funcionamiento: algoritmo de Kruskal sobre la version no dirigida del grafo (el peso de cada par
es el del portal mas barato entre los dos). Toma siempre la arista de menor costo y la descarta si
sus dos lugares ya estan en la misma componente.
Entradas: g (grafo)
Salidas: cantidad de aristas del arbol de expansion minima (cantidad - 1 si todo esta unido)
*/
int kruskal(struct Grafo *g);

/*
Funcionamiento: algoritmo de Warshall. Calcula si existe un camino de cada lugar a cada otro.
Entradas: g (grafo), alcanza (matriz de salida: 1 si hay camino de origen a destino, 0 si no)
Salidas: ninguna (llena la matriz alcanza)
*/
void calcularAlcance(struct Grafo *g, int alcanza[MAX_LUGARES][MAX_LUGARES]);

/*
Funcionamiento: usa Warshall para buscar un par de lugares sin camino, agrega un portal entre ellos
y repite hasta que desde cualquier lugar se pueda llegar a cualquier otro.
Entradas: g (grafo)
Salidas: cantidad de portales agregados
*/
int repararDirecciones(struct Grafo *g);

/*
Funcionamiento: deja el mundo conexo: cuenta componentes, las une, verifica con Kruskal y repara
las direcciones con Warshall. Imprime un resumen.
Entradas: g (grafo con los portales ya generados)
Salidas: ninguna (modifica la matriz del grafo)
*/
void asegurarConexion(struct Grafo *g);

#endif