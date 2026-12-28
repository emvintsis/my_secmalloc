# Exercice 1 : complète ce Makefile en suivant la leçon.
# Rappel : les lignes de commande commencent par une TABULATION.

CC = gcc
CFLAGS = -I./include -Wall -Wextra -Werror -g
OBJS = src/outils.o
SLIB = liboutils.a

# TODO 1 : ajoute à CFLAGS l'option qui sert à gdb.

# TODO 2 : "make static" doit créer liboutils.a à partir de $(OBJS).
static: liboutils.a # je cree static a partir de lib.a cree juste en dessous

liboutils.a: $(OBJS) # dependance de outils.o
	ar rcs $(SLIB) $^

# TODO 3 : "make test" doit compiler puis lancer test/test (avec -lcriterion).
test/test: test/test.o src/outils.o # je cree test en deux temps d'abord je compile 
	$(CC) $(CFLAGS) -o $@ $^ -lcriterion

test: test/test # ensuite j'execute
	./$^

# TODO 4 : modifier include/outils.h doit provoquer une recompilation.

$(OBJS) test/test.o: include/outils.h

# TODO 5 : "make clean" doit supprimer tout ce qui a été généré.

clean:
	$(RM) test/test liboutils.a test/*.o src/*.o

# TODO 6 : déclare les cibles qui ne sont pas des fichiers.

.PHONY : static test clean
