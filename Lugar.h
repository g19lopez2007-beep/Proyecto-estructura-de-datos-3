#ifndef LUGAR_H
#define LUGAR_H

#include "Banda.h"

#define BIENESTAR_MAXIMO 100
#define BIENESTAR_PROYECTO 5

struct Lugar {
    /*
    Funcionamiento: el estado de un lugar del mundo (el numero del lugar es el mismo que en el grafo).
    Entrada: bienestar (metrica de 0 a BIENESTAR_MAXIMO), ataque (desgaste que causa el actor local al
    llegar la banda, 0 si no hay actor), actor (nombre del actor local) y proyecto (nombre del proyecto
    danino que se esta realizando, texto vacio si no hay).
    */
    int bienestar;
    int ataque;
    char actor[50];
    char proyecto[50];
};

/*
Funcionamiento: inicia todos los lugares al azar: bienestar de 20 a 80, y cada lugar puede tener
un actor local (50%) y un proyecto danino (40%), con nombres tomados de los archivos.
Entradas: lugares (arreglo de salida), cantidad (cuantos lugares), archivoActores y archivoProyectos (rutas)
Salidas: 1 si se pudo, 0 si no se pudo leer algun archivo
*/
int iniciarLugares(struct Lugar lugares[], int cantidad, char archivoActores[], char archivoProyectos[]);

/*
Funcionamiento: muestra el nombre del lugar, su bienestar, su actor y su proyecto.
Entradas: lugar, nombre (nombre del lugar)
Salidas: ninguna (imprime en pantalla)
*/
void mostrarLugar(struct Lugar *lugar, char nombre[]);

/*
Funcionamiento: si hay un actor local, ataca a la banda: todos los miembros reciben desgaste igual al ataque.
Entradas: lugar, banda, profesiones
Salidas: ninguna (modifica la banda)
*/
void recibirAtaque(struct Lugar *lugar, struct Banda *banda, struct Profesion profesiones[]);

/*
Funcionamiento: sube el bienestar del lugar (hasta BIENESTAR_MAXIMO). Si llega al maximo,
el lugar queda liberado: se van el actor y el proyecto.
Entradas: lugar, puntos (bienestar que se suma)
Salidas: 1 si el lugar quedo liberado con este cambio, 0 si no
*/
int mejorarBienestar(struct Lugar *lugar, int puntos);

/*
Funcionamiento: los proyectos daninos avanzan: cada lugar que tiene un proyecto pierde BIENESTAR_PROYECTO de bienestar (minimo 0).
Entradas: lugares, cantidad (cuantos lugares)
Salidas: ninguna (modifica los lugares)
*/
void avanzarProyectos(struct Lugar lugares[], int cantidad);

#endif