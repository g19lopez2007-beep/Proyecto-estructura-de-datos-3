# Makefile del proyecto El Calabozo.
# make       -> compila el juego (ejecutable: prog)
# make run   -> compila y ejecuta
# make clean -> borra el ejecutable y los .o generados

CC = gcc
CFLAGS = -Wall -Wextra -std=c99

# Archivos .c del juego (se agregan aqui a medida que se crean)
FUENTES = main.c Grafo.c Conectividad.c Dijkstra.c Banda.c Lugar.c Mision.c Juego.c Guardado.c

# Todos los .h: si cambia alguno, se vuelve a compilar
HEADERS = $(wildcard *.h)

all: prog

prog: $(FUENTES) $(HEADERS)
	$(CC) $(CFLAGS) -o prog $(FUENTES)

run: prog
	./prog

clean:
	rm -f prog *.o

.PHONY: all run clean