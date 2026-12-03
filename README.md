# El Calabozo, versión apoyo mutuo

Proyecto 3 del curso de Estructuras de Datos. Una banda de personas con distintas profesiones viaja por un mundo de lugares conectados por portales, ayuda a los lugares a recuperar su bienestar y se enfrenta a enemigos y proyectos dañinos, sin dinero y apoyándose entre sí. El tema es solarpunk y anarquista, como en los proyectos anteriores.

- **Integrante:** Gustavo López

## Cómo compilar y ejecutar

Requiere gcc y make. Hay que ejecutarlo desde la carpeta del proyecto, porque lee los archivos de la carpeta **datos**.

```
make          # compila el juego (ejecutable: prog)
make run      # compila y ejecuta
make clean    # borra el ejecutable, los .o y la partida guardada
```

Al iniciar hay un menú: **1. Juego nuevo** (pide cuántos lugares, 100, 150 o 200, y qué tan densos son los portales, de muy densa a muy escasa) o **2. Cargar partida**. Durante el juego, el menú de cada turno es:

1. Ver lugares cercanos
2. Viajar
3. Hacer una tarea
4. Cumplir la misión
5. Misiones especiales
6. Ver la banda
7. Guardar partida
8. Salir

## Cómo funciona el juego

### El mundo

El mundo es un **grafo dirigido con pesos**, guardado en una **matriz de adyacencia** dentro de un solo `struct` (un `calloc`, así se guarda con un solo `fwrite`). Cada lugar tiene nombre; cada portal tiene un peso de 1 a 10 que es el desgaste de cruzarlo.

Los portales se generan al azar según la densidad elegida (en probabilidad por mil: muy densa 300, densa 150, normal 60, escasa 20, muy escasa 7). Después se **verifica y repara** el mundo:

1. **DFS con pila** para encontrar las componentes conexas (viendo los portales sin dirección). Si hay islas, se unen con portales en los dos sentidos.
2. **Kruskal** comprueba que existe un árbol de recubrimiento (N-1 aristas), es decir, que no queda ningún lugar aislado.
3. **Warshall** calcula quién puede llegar a quién, y agrega un portal a la vez donde falte un camino de regreso, hasta que desde cualquier lugar se pueda llegar a cualquier otro.

Cada lugar queda con al menos un portal de entrada y uno de salida. El jugador solo ve los **15 lugares más cercanos**, calculados con **Dijkstra** (tabla de distancias y anterior, sin heap).

### Viajar y el desgaste

Viajar cuesta salud. Al cruzar un portal de peso *p*, cada persona pierde *p* de salud física y *p / 2* de salud mental (división entera). Quien llega a 0 de salud física muere y quien llega a 0 de mental abandona la banda. Antes de viajar se muestra el camino de menor costo, el desgaste total y se pide confirmación. El viaje se recorre portal por portal, así que alguien puede morir a mitad de camino.

### La banda

- Empieza con **3 personas de profesiones distintas** (hay 10 profesiones: mago, guerrero, cazador, clérigo, pícaro, bardo, alquimista, druida, herrero y monje). La primera persona siempre tiene una tarea que recupera salud física, para que ninguna banda se quede sin cura.
- Cada persona tiene su **lista de tareas** propia (lista enlazada simple): *ayudar al lugar* (sube el bienestar del lugar y cuesta salud a la banda), o *recuperar* salud física o mental (recupera 30 a toda la banda, sin pasar del máximo de cada persona).
- **Cuarta persona temporal:** al llegar a un lugar hay un 25 % de probabilidad de que una persona con una profesión que la banda no tiene pida unirse. El jugador acepta o rechaza; si acepta, se queda 5 turnos y luego se va.

### Los lugares

Cada lugar tiene un **bienestar** de 0 a 100. Puede tener un **enemigo** (50 %), que ataca a la banda al llegar con un desgaste de 10 o 20, y un **proyecto dañino** (40 %), que baja el bienestar del lugar 5 puntos cada vez que la banda viaja. Cuando el bienestar llega a 100 el lugar queda **liberado** y se van el enemigo y el proyecto.

### Misiones

- **Misión principal:** una tarea de la profesión de un miembro al azar, en uno de los 15 lugares más cercanos. Hay que llegar al lugar y tener esa profesión en la banda. Al cumplirla, el lugar sube el doble del efecto de la tarea y toda la banda se cura un poco.
- **Misión especial:** ver la funcionalidad extra más abajo.

### Guardar y cargar

La opción 7 guarda la partida en `partida.sav` (binario): el grafo completo con un solo `fwrite`, los lugares, las misiones, y la banda persona por persona con sus tareas. Las profesiones se vuelven a leer de los archivos de datos. Al cargar se valida cada dato leído (cantidades, rangos, profesiones); si el archivo no existe o está dañado, el juego avisa y no deja memoria sin liberar.

## Funcionalidad extra: misiones especiales

Siempre hay **una misión especial activa** (apenas se cumple, aparece otra). Es **opcional**: no hacerla no afecta el juego, pero cumplirla mejora a la banda. La misión es **liberar un lugar cercano que tenga un enemigo o un proyecto dañino**, y se puede lograr con tareas o con la misión principal. La opción 5 del menú muestra cuál es, cuánto bienestar tiene el lugar y el camino de menor costo para llegar.

Al cumplirla, el jugador **elige una persona** de la banda y **una estadística** (salud física o mental); su valor máximo sube una cantidad al azar entre `SUBIDA_MINIMA` y `SUBIDA_MAXIMA` (10 y 20, incluidos, definidos en `Especial.h`). Para esto cada persona guarda su propio máximo de salud, que empieza igual al de su profesión.

## Archivos de datos

| Archivo         | Contenido                                           | Cantidad |
| --------------- | --------------------------------------------------- | -------- |
| datos/lugares   | un nombre de lugar por línea                        | 200      |
| datos/personas  | un nombre por línea                                 | 500      |
| datos/profesiones | nombre;salud mental;salud física                  | 10       |
| datos/tareas    | profesión;nombre;tipo (P, F o M);efecto;costo       | 30       |
| datos/actores   | un nombre de enemigo por línea                      | 12       |
| datos/proyectos | un nombre de proyecto dañino por línea              | 12       |

## Organización del código

| Archivo            | Qué contiene                                                                                       |
| ------------------ | -------------------------------------------------------------------------------------------------- |
| Grafo.c/.h         | El grafo con matriz de adyacencia, lectura de nombres y generación de portales por densidad.       |
| Conectividad.c/.h  | Componentes conexas (DFS), unión de islas, Kruskal, Warshall y reparación del mundo.              |
| Dijkstra.c/.h      | Camino de menor costo, impresión del camino y los 15 lugares más cercanos.                         |
| Banda.c/.h         | Profesiones, tareas, personas, la banda, el desgaste, la recuperación y las personas temporales.   |
| Lugar.c/.h         | Bienestar, enemigos y proyectos dañinos de cada lugar.                                             |
| Mision.c/.h        | Misiones principales: crear, mostrar y cumplir.                                                    |
| Especial.c/.h      | Misiones especiales y mejora de estadísticas (funcionalidad extra).                                |
| Juego.c/.h         | El menú de cada turno, viajar, hacer tareas y la entrada de opciones.                              |
| Guardado.c/.h      | Guardar y cargar la partida.                                                                       |
| Colores.h          | Colores y línea separadora de la terminal.                                                         |
| main.c             | Menú inicial y creación o carga de la partida.                                                     |
