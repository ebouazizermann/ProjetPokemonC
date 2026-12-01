CC= gcc
CFLAGS= -O2 -Wall -Wextra -Werror -ansi -Iinclude
CLIBS= -lm
EXE= executable
OBJ= src/main.o \
	src/pokemon.o \
	src/capacite.o \
	src/combat.o 
	
	

$(EXE) : $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(CLIBS)

src/main.o : src/main.c include/combat.h include/pokemon.h include/capacite.h
src/pokemon.o : src/pokemon.c include/pokemon.h
src/capacite.o : src/capacite.c include/capacite.h include/pokemon.h
src/combat.o : src/combat.c include/combat.h include/pokemon.h include/capacite.h

%.o : %.c 
	$(CC) $(CFLAGS) -c $< -o $@

clean :
	rm -rf $(OBJ)
	rm -rf $(EXE)