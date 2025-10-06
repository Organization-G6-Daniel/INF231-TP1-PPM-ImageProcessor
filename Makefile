# Makefile pour le projet .PPM (INF231)
CC = gcc
CFLAGS = -Wall -Wextra -std=c11
SRC = main.c commande.c ppm.c
OBJ = $(SRC:.c=.o)
EXEC = ppmviewer

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CC) $(CFLAGS) -o $(EXEC) $(OBJ)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(EXEC)

run: $(EXEC)
	./$(EXEC)

.PHONY: all clean run
