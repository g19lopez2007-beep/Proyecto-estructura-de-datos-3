#ifndef BANDA_H
#define BANDA_H

#define CANTIDAD_PROFESIONES 10
#define TAMANO_BANDA 3
#define TURNOS_TEMPORAL 5
#define PROBABILIDAD_TEMPORAL 25
#define ARCHIVO_PERSONAS "datos/personas"

struct Tarea {
    /*
    Funcionamiento: una cosa que puede hacer una persona en un lugar. Es un nodo de una lista simple.
    Entrada: nombre, tipo ('P' resolver un problema, 'F' recuperar salud fisica, 'M' recuperar salud mental),
    efecto (bienestar que sube en el lugar si es 'P', o salud que recupera la banda si es 'F' o 'M')
    y costo (esfuerzo de la persona, solo en las 'P').
    */
    char nombre[50];
    char tipo;
    int efecto;
    int costo;
    struct Tarea *siguiente;
};

struct Profesion {
    /*
    Funcionamiento: plantilla de una profesion. De aqui se copian los valores y las tareas al crear una persona.
    Entrada: nombre, salud mental y fisica inicial (que tambien es la maxima) y la lista de tareas.
    */
    char nombre[50];
    int saludMental;
    int saludFisica;
    struct Tarea *tareas;
};

struct Persona {
    /*
    Funcionamiento: un miembro de la banda. Es un nodo de una lista simple.
    Entrada: nombre, profesion (posicion en el arreglo de profesiones), salud actual y su lista propia de tareas.
    turnosRestantes vale 0 si es miembro fijo, o los turnos que le quedan si es una persona temporal.
    */
    char nombre[50];
    int profesion;
    int saludMental;
    int saludFisica;
    int maxMental;
    int maxFisica;
    int turnosRestantes;
    struct Tarea *tareas;
    struct Persona *siguiente;
};

struct Banda {
    /*
    Funcionamiento: el grupo completo. Aqui vive la lista de miembros.
    Entrada: lista de miembros, cuantos hay, el lugar donde esta la banda y el turno actual.
    */
    struct Persona *miembros;
    int cantidad;
    int lugarActual;
    int turno;
};

// PROFESIONES

/*
Funcionamiento: lee el archivo de profesiones (nombre;mental;fisica) y el de tareas
(profesion;nombre;tipo;efecto;costo) y llena el arreglo de profesiones.
Entradas: archivoProfesiones y archivoTareas (rutas), profesiones (arreglo de salida, tamano CANTIDAD_PROFESIONES)
Salidas: 1 si se leyeron bien las CANTIDAD_PROFESIONES profesiones, 0 si no
*/
int leerProfesiones(char archivoProfesiones[], char archivoTareas[], struct Profesion profesiones[]);

/*
Funcionamiento: libera las listas de tareas de todas las profesiones.
Entradas: profesiones (arreglo de profesiones)
Salidas: ninguna (libera memoria)
*/
void liberarProfesiones(struct Profesion profesiones[]);

// BANDA

/*
Funcionamiento: elige un nombre al azar de un archivo con un nombre por linea.
Entradas: archivo (ruta), nombre (texto donde se guarda, de 50 caracteres)
Salidas: 1 si se pudo elegir, 0 si no
*/
int nombreAlAzar(char archivo[], char nombre[]);

/*
Funcionamiento: crea la banda con TAMANO_BANDA personas de profesiones distintas y nombres al azar.
Cada persona recibe una copia de las tareas de su profesion.
Entradas: profesiones (arreglo ya leido), archivoNombres (ruta del archivo de nombres)
Salidas: puntero a la banda, o NULL si hubo un error
*/
struct Banda *crearBanda(struct Profesion profesiones[], char archivoNombres[]);

/*
Funcionamiento: baja la salud de todos los miembros por usar un portal o hacer un esfuerzo:
la fisica baja peso y la mental baja peso / 2 (division entera). Quien llega a 0 de fisica muere,
y quien llega a 0 de mental abandona la banda. Los dos casos se sacan de la lista y se avisa.
Entradas: banda, peso (desgaste del portal o costo de la tarea), profesiones (para mostrar el nombre de la profesion)
Salidas: ninguna (modifica la banda)
*/
void aplicarDesgaste(struct Banda *banda, int peso, struct Profesion profesiones[]);

/*
Funcionamiento: crea una persona temporal con nombre al azar y una profesion que no tenga nadie de la banda.
Queda con TURNOS_TEMPORAL turnos. No se agrega a la banda todavia.
Entradas: banda, profesiones, archivoNombres (ruta)
Salidas: puntero a la persona, o NULL si hubo un error
*/
struct Persona *crearTemporal(struct Banda *banda, struct Profesion profesiones[], char archivoNombres[]);

/*
Funcionamiento: libera una persona que no esta en la banda (por ejemplo, una temporal rechazada) y sus tareas.
Entradas: persona
Salidas: ninguna (libera memoria)
*/
void liberarPersona(struct Persona *persona);

/*
Funcionamiento: agrega una persona al final de la lista de miembros de la banda.
Entradas: banda, persona
Salidas: ninguna (modifica la banda)
*/
void agregarPersona(struct Banda *banda, struct Persona *persona);

/*
Funcionamiento: pasa un turno: a cada persona temporal le baja un turno restante, y la que llega a 0 se va de la banda.
Entradas: banda, profesiones
Salidas: ninguna (modifica la banda)
*/
void pasarTurno(struct Banda *banda, struct Profesion profesiones[]);

/*
Funcionamiento: recupera salud de todos los miembros, sin pasar del maximo de su profesion.
Entradas: banda, profesiones, fisica y mental (puntos que se recuperan de cada una)
Salidas: ninguna (modifica la banda)
*/
void recuperarBanda(struct Banda *banda, int fisica, int mental);

/*
Funcionamiento: muestra cada miembro con su profesion, su salud y sus tareas.
Entradas: banda, profesiones
Salidas: ninguna (imprime en pantalla)
*/
void mostrarBanda(struct Banda *banda, struct Profesion profesiones[]);

/*
Funcionamiento: libera la banda, sus miembros y las tareas de cada miembro.
Entradas: banda
Salidas: ninguna (libera memoria)
*/
void liberarBanda(struct Banda *banda);

#endif