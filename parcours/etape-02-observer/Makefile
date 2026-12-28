CC = gcc
CFLAGS = -Wall -Wextra -Werror -Wno-unused-function -g -fPIC

all: observateur.so cible

observateur.so: observateur.c
	$(CC) $(CFLAGS) -shared $< -o $@ -ldl

cible: cible.c
	$(CC) -Wall -Wextra -g -O0 -fno-builtin $< -o $@

clean:
	$(RM) observateur.so cible

.PHONY: all clean
