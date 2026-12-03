#ifndef GUARDADO_H
#define GUARDADO_H

#include "Grafo.h"
#include "Banda.h"
#include "Lugar.h"
#include "Mision.h"
#include "Especial.h"

#define ARCHIVO_PARTIDA "partida.sav"
#define MAX_TAREAS_PERSONA 20

/*
Funcionamiento: guarda la partida en un archivo binario: el grafo completo (un solo fwrite), los lugares,
la mision, los datos de la banda y, persona por persona, sus tareas. Las profesiones no se guardan
porque se vuelven a leer de los archivos de datos.
Entradas: archivo (ruta), g, lugares, banda, mision
Salidas: 1 si se guardo bien, 0 si no
*/
int guardarPartida(char archivo[], struct Grafo *g, struct Lugar lugares[], struct Banda *banda, struct Mision *mision, struct Especial *especial);

/*
Funcionamiento: carga una partida guardada. Revisa que los datos leidos tengan sentido y,
si el archivo no existe o esta danado, no deja memoria sin liberar.
Entradas: archivo (ruta), lugares (salida), banda (salida, se crea aqui), mision (salida)
Salidas: puntero al grafo cargado, o NULL si no se pudo cargar
*/
struct Grafo *cargarPartida(char archivo[], struct Lugar lugares[], struct Banda **banda, struct Mision *mision, struct Especial *especial);

#endif