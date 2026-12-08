CC= gcc
CFLAGS= -O2 -Wall -Wextra -Werror -ansi -Iinclude
CLIBS= -lm
EXE= executable
OBJ= src/main.o \
	src/pokemon.o \
	src/capacite.o \
	src/combat.o \
	src/carte.o \
	src/interface.o \
	src/progression.o \
	src/stockage.o \
	src/evenement.o


$(EXE) : $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(CLIBS)

src/main.o : src/main.c include/interface.h
src/pokemon.o : src/pokemon.c include/pokemon.h
src/capacite.o : src/capacite.c include/capacite.h include/pokemon.h
src/combat.o : src/combat.c include/combat.h include/pokemon.h include/capacite.h include/interface.h
src/carte.o : src/carte.c include/carte.h
src/stockage.o : src/stockage.c include/stockage.h include/pokemon.h
src/evenement.o : src/evenement.c include/evenement.h include/interface.h include/combat.h include/stockage.h
src/interface.o : src/interface.c include/interface.h include/evenement.h include/stockage.h include/pokemon.h include/capacite.h include/carte.h
src/progression.o : src/progression.c include/progression.h include/pokemon.h include/capacite.h

%.o : %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean :
	rm -rf $(OBJ)
	rm -rf $(EXE)
