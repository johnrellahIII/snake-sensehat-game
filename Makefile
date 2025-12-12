INCLUDE := -I ~/include
LDFLAGS := -L ~/lib -lsense -lm

all: snake

snake: main.o input.o output.o
	gcc -o snake main.o input.o output.o $(LDFLAGS)

clean:
	rm -f *.o snake

main.o: main.c project.h
	gcc -c main.c $(INCLUDE)

input.o: input.c project.h
	gcc -c input.c $(INCLUDE)

output.o: output.c project.h
	gcc -c output.c $(INCLUDE)

run: snake
	sudo ./snake

.PHONY: all clean run
