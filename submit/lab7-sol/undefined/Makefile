CFLAGS = -g -Wall -std=c18

# this is the standard make variable to specify flags needed by the linker.
# in particular, the -L DIR telling the linker to search DIR for libraries.
LDFLAGS = -L DIR

# this is the standard make variable to specify needed libraries using -l
LDLIBS = 

TARGETS = hello

all:		$(TARGETS)	

# link objects into hello executable
hello:		main.o greet.o
		$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

main.o: 	greet.h greet.o
		gcc -std=c2x -g -Wall -c main.c

greet.o: 	greet.h
		gcc -std=c2x -g -Wall -c greet.c 
		

.PHONY:		clean
clean:
		rm -f *.o *~ $(TARGETS)

