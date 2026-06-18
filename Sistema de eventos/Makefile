CC = gcc
CFLAGS = -Wall -Iinclude -std=c99
SRC = src/fila.c src/participante.c src/evento.c src/inscricao.c src/menu.c main.c
OBJ = src/fila.o src/participante.o src/evento.o src/inscricao.o src/menu.o main.o
TARGET = bin/sistema_eventos.exe

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET)

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

main.o: main.c
	$(CC) $(CFLAGS) -c main.c -o main.o

clean:
	rm -f src/*.o *.o bin/sistema_eventos.exe