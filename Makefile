.PHONY: clean

COMP=gcc -Wall -pedantic
SANITIZE=-fsanitize=address -fsanitize=undefined -fsanitize=leak
OBJECTS=$(OBJ)dsp.o
SRC=src/
OBJ=obj/
HAS_OBJ=ls $(OBJ) 2> /dev/null || mkdir $(OBJ)

all: dsp.o
	$(HAS_OBJ)
	$(COMP) $(OBJECTS) $(SRC)file_frontend.c -o dsploop

sanitized: dsp.o
	$(HAS_OBJ)
	$(COMP) $(SANITIZE) $(OBJECTS) $(SRC)file_frontend.c -o dsploop

dsp.o:
	$(HAS_OBJ)
	$(COMP) -c $(SRC)dsp.c
	mv dsp.o $(OBJ)

clean:
	rm $(OBJ)*.o
	rmdir $(OBJ)
	rm dsploop