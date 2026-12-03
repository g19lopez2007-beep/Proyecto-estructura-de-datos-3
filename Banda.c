#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Banda.h"
#include "Colores.h"

static void agregarTarea(struct Tarea **lista, struct Tarea *nueva) {
    /*
    Funcionamiento: agrega una tarea al final de una lista simple de tareas.
    Entradas: lista (direccion del inicio de la lista), nueva (tarea a agregar)
    Salidas: ninguna (modifica la lista)
    */
    struct Tarea *actual;

    if (*lista == NULL) {
        *lista = nueva;
        return;
    }
    actual = *lista;
    while (actual->siguiente != NULL) {
        actual = actual->siguiente;
    }
    actual->siguiente = nueva;
}

static struct Tarea *copiarTareas(struct Tarea *original) {
    /*
    Funcionamiento: hace una copia nodo por nodo de una lista de tareas.
    Entradas: original (inicio de la lista a copiar)
    Salidas: inicio de la lista copiada (NULL si la original esta vacia)
    */
    struct Tarea *copia = NULL;
    struct Tarea *nueva;

    while (original != NULL) {
        nueva = calloc(1, sizeof(struct Tarea));
        if (nueva == NULL) {
            return copia;
        }
        *nueva = *original;
        nueva->siguiente = NULL;
        agregarTarea(&copia, nueva);
        original = original->siguiente;
    }

    return copia;
}

static void liberarTareas(struct Tarea *lista) {
    /*
    Funcionamiento: libera una lista de tareas nodo por nodo.
    Entradas: lista (inicio de la lista)
    Salidas: ninguna (libera memoria)
    */
    struct Tarea *siguiente;

    while (lista != NULL) {
        siguiente = lista->siguiente;
        free(lista);
        lista = siguiente;
    }
}

int leerProfesiones(char archivoProfesiones[], char archivoTareas[], struct Profesion profesiones[]) {
    FILE *entrada;
    char linea[120];
    int leidas = 0;
    int numero;
    struct Tarea *nueva;

    entrada = fopen(archivoProfesiones, "r");
    if (entrada == NULL) {
        printf("No se pudo abrir el archivo %s\n", archivoProfesiones);
        return 0;
    }
    while (leidas < CANTIDAD_PROFESIONES && fgets(linea, sizeof(linea), entrada) != NULL) {
        profesiones[leidas].tareas = NULL;
        if (sscanf(linea, "%49[^;];%d;%d", profesiones[leidas].nombre, &profesiones[leidas].saludMental, &profesiones[leidas].saludFisica) == 3) {
            leidas = leidas + 1;
        }
    }
    fclose(entrada);
    if (leidas != CANTIDAD_PROFESIONES) {
        return 0;
    }

    entrada = fopen(archivoTareas, "r");
    if (entrada == NULL) {
        printf("No se pudo abrir el archivo %s\n", archivoTareas);
        return 0;
    }
    while (fgets(linea, sizeof(linea), entrada) != NULL) {
        nueva = calloc(1, sizeof(struct Tarea));
        if (nueva == NULL) {
            break;
        }
        if (sscanf(linea, "%d;%49[^;];%c;%d;%d", &numero, nueva->nombre, &nueva->tipo, &nueva->efecto, &nueva->costo) == 5
            && numero >= 1 && numero <= CANTIDAD_PROFESIONES) {
            agregarTarea(&profesiones[numero - 1].tareas, nueva);
        } else {
            free(nueva);
        }
    }
    fclose(entrada);

    return 1;
}

void liberarProfesiones(struct Profesion profesiones[]) {
    for (int i = 0; i < CANTIDAD_PROFESIONES; i++) {
        liberarTareas(profesiones[i].tareas);
        profesiones[i].tareas = NULL;
    }
}

int nombreAlAzar(char archivo[], char nombre[]) {
    FILE *entrada;
    char linea[50];
    int lineas = 0;
    int elegida;
    int longitud;

    entrada = fopen(archivo, "r");
    if (entrada == NULL) {
        printf("No se pudo abrir el archivo %s\n", archivo);
        return 0;
    }
    while (fgets(linea, sizeof(linea), entrada) != NULL) {
        lineas = lineas + 1;
    }
    if (lineas == 0) {
        fclose(entrada);
        return 0;
    }

    elegida = rand() % lineas;
    rewind(entrada);
    for (int i = 0; i <= elegida; i++) {
        fgets(linea, sizeof(linea), entrada);
    }
    fclose(entrada);

    longitud = strlen(linea);
    if (longitud > 0 && linea[longitud - 1] == '\n') {
        linea[longitud - 1] = '\0';
    }
    strcpy(nombre, linea);

    return 1;
}

static int curaFisica(struct Profesion *profesion) {
    /*
    Funcionamiento: revisa si una profesion tiene alguna tarea que recupera salud fisica.
    Entradas: profesion (plantilla de la profesion)
    Salidas: 1 si tiene una tarea de tipo 'F', 0 si no
    */
    struct Tarea *tarea = profesion->tareas;

    while (tarea != NULL) {
        if (tarea->tipo == 'F') {
            return 1;
        }
        tarea = tarea->siguiente;
    }

    return 0;
}

struct Banda *crearBanda(struct Profesion profesiones[], char archivoNombres[]) {
    struct Banda *banda;
    struct Persona *persona;
    struct Persona *ultima = NULL;
    int usada[CANTIDAD_PROFESIONES] = {0};
    int profesion;

    banda = calloc(1, sizeof(struct Banda));
    if (banda == NULL) {
        return NULL;
    }
    banda->turno = 1;

    for (int i = 0; i < TAMANO_BANDA; i++) {
        persona = calloc(1, sizeof(struct Persona));
        if (persona == NULL || !nombreAlAzar(archivoNombres, persona->nombre)) {
            free(persona);
            liberarBanda(banda);
            return NULL;
        }
        // Cada persona tiene una profesion distinta
        // Cada persona tiene una profesion distinta, y la primera siempre puede recuperar salud fisica
        do {
            profesion = rand() % CANTIDAD_PROFESIONES;
        } while (usada[profesion] || (i == 0 && !curaFisica(&profesiones[profesion])));
        usada[profesion] = 1;

        persona->profesion = profesion;
        persona->saludMental = profesiones[profesion].saludMental;
        persona->saludFisica = profesiones[profesion].saludFisica;
        persona->tareas = copiarTareas(profesiones[profesion].tareas);

        if (ultima == NULL) {
            banda->miembros = persona;
        } else {
            ultima->siguiente = persona;
        }
        ultima = persona;
        banda->cantidad = banda->cantidad + 1;
    }

    return banda;
}

void aplicarDesgaste(struct Banda *banda, int peso, struct Profesion profesiones[]) {
    struct Persona *actual = banda->miembros;
    struct Persona *anterior = NULL;
    struct Persona *siguiente;
    int sale;

    while (actual != NULL) {
        siguiente = actual->siguiente;
        actual->saludFisica = actual->saludFisica - peso;
        actual->saludMental = actual->saludMental - peso / 2;
        sale = 0;

        if (actual->saludFisica <= 0) {
            printf(COLOR_ROJO "%s (%s) murio por el desgaste.\n" COLOR_RESET, actual->nombre, profesiones[actual->profesion].nombre);
            sale = 1;
        } else if (actual->saludMental <= 0) {
            printf(COLOR_AMARILLO "%s (%s) abandono la banda agotado/a.\n" COLOR_RESET, actual->nombre, profesiones[actual->profesion].nombre);
            sale = 1;
        }

        if (sale) {
            if (anterior == NULL) {
                banda->miembros = siguiente;
            } else {
                anterior->siguiente = siguiente;
            }
            liberarTareas(actual->tareas);
            free(actual);
            banda->cantidad = banda->cantidad - 1;
        } else {
            anterior = actual;
        }
        actual = siguiente;
    }
}

struct Persona *crearTemporal(struct Banda *banda, struct Profesion profesiones[], char archivoNombres[]) {
    struct Persona *persona;
    struct Persona *miembro;
    int profesion;
    int repetida;

    persona = calloc(1, sizeof(struct Persona));
    if (persona == NULL || !nombreAlAzar(archivoNombres, persona->nombre)) {
        free(persona);
        return NULL;
    }

    do {
        profesion = rand() % CANTIDAD_PROFESIONES;
        repetida = 0;
        miembro = banda->miembros;
        while (miembro != NULL) {
            if (miembro->profesion == profesion) {
                repetida = 1;
            }
            miembro = miembro->siguiente;
        }
    } while (repetida);

    persona->profesion = profesion;
    persona->saludMental = profesiones[profesion].saludMental;
    persona->saludFisica = profesiones[profesion].saludFisica;
    persona->turnosRestantes = TURNOS_TEMPORAL;
    persona->tareas = copiarTareas(profesiones[profesion].tareas);

    return persona;
}

void liberarPersona(struct Persona *persona) {
    liberarTareas(persona->tareas);
    free(persona);
}

void agregarPersona(struct Banda *banda, struct Persona *persona) {
    struct Persona *ultima = banda->miembros;

    persona->siguiente = NULL;
    if (ultima == NULL) {
        banda->miembros = persona;
    } else {
        while (ultima->siguiente != NULL) {
            ultima = ultima->siguiente;
        }
        ultima->siguiente = persona;
    }
    banda->cantidad = banda->cantidad + 1;
}

void pasarTurno(struct Banda *banda, struct Profesion profesiones[]) {
    struct Persona *actual = banda->miembros;
    struct Persona *anterior = NULL;
    struct Persona *siguiente;
    int sale;

    while (actual != NULL) {
        siguiente = actual->siguiente;
        sale = 0;
        if (actual->turnosRestantes > 0) {
            actual->turnosRestantes = actual->turnosRestantes - 1;
            sale = (actual->turnosRestantes == 0);
        }

        if (sale) {
            printf(COLOR_AMARILLO "%s (%s) se despide y deja la banda.\n" COLOR_RESET, actual->nombre, profesiones[actual->profesion].nombre);
            if (anterior == NULL) {
                banda->miembros = siguiente;
            } else {
                anterior->siguiente = siguiente;
            }
            liberarTareas(actual->tareas);
            free(actual);
            banda->cantidad = banda->cantidad - 1;
        } else {
            anterior = actual;
        }
        actual = siguiente;
    }
}

void recuperarBanda(struct Banda *banda, struct Profesion profesiones[], int fisica, int mental) {
    struct Persona *persona = banda->miembros;
    int maxFisica;
    int maxMental;

    while (persona != NULL) {
        maxFisica = profesiones[persona->profesion].saludFisica;
        maxMental = profesiones[persona->profesion].saludMental;
        persona->saludFisica = persona->saludFisica + fisica;
        persona->saludMental = persona->saludMental + mental;
        if (persona->saludFisica > maxFisica) {
            persona->saludFisica = maxFisica;
        }
        if (persona->saludMental > maxMental) {
            persona->saludMental = maxMental;
        }
        persona = persona->siguiente;
    }
}

void mostrarBanda(struct Banda *banda, struct Profesion profesiones[]) {
    struct Persona *persona = banda->miembros;
    struct Tarea *tarea;
    int numero = 1;

    printf(SEPARADOR "\n" COLOR_CYAN "Banda (%d personas)\n" COLOR_RESET, banda->cantidad);
    while (persona != NULL) {
        printf("%d. %s, %s | Mental %d/%d | Fisica %d/%d\n", numero, persona->nombre, profesiones[persona->profesion].nombre,
               persona->saludMental, profesiones[persona->profesion].saludMental,
               persona->saludFisica, profesiones[persona->profesion].saludFisica);
        tarea = persona->tareas;
        while (tarea != NULL) {
            if (tarea->tipo == 'P') {
                printf("     - %s (ayuda al lugar: bienestar +%d, cuesta %d de salud)\n", tarea->nombre, tarea->efecto, tarea->costo);
            } else if (tarea->tipo == 'F') {
                printf("     - %s (recupera %d de salud fisica)\n", tarea->nombre, tarea->efecto);
            } else {
                printf("     - %s (recupera %d de salud mental)\n", tarea->nombre, tarea->efecto);
            }
            tarea = tarea->siguiente;
        }
        persona = persona->siguiente;
        numero = numero + 1;
    }
}

void liberarBanda(struct Banda *banda) {
    struct Persona *actual = banda->miembros;
    struct Persona *siguiente;

    while (actual != NULL) {
        siguiente = actual->siguiente;
        liberarTareas(actual->tareas);
        free(actual);
        actual = siguiente;
    }
    free(banda);
}