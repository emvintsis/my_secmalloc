# Exercice 2 : écris ce Makefile, sur le modèle de l'étape 0.
# "make test" doit compiler src/arene.c et test/test.c, puis lancer test/test.
# "make clean" doit supprimer les fichiers générés.

CC = gcc
CFLAGS = -I./include -Wall -Wextra -Werror -g
OBJS = src/arene.o

test/test: src/arene.c test/test.c
	$(CC) $(CFLAGS) -o $@ $^ -lcriterion

test: test/test
	./$^

clean:
	$(RM) test/test test/*.o src/*.o



.PHONY: test clean
