CFLAGS = -g -Wall -std=c2x

# this is the standard make variable to specify flags needed by the linker.
# in particular, the -L DIR telling the linker to search DIR for libraries.
LDFLAGS =

# this is the standard make variable to specify needed libraries using -l
LDLIBS = 

multiple-defs: 	main.o f.o 
		$(CC) $(LDFLAGS) main.o f.o $(LDLIBS) -o $@

main.o: 	main.c f.h  
		gcc -std=c2x -g -Wall -c main.c

f.o: 		f.c f.h 
		gcc -std=c2x -g Wall -c f.c 

.PHONY:		clean
clean:
		rm -f *.o multiple-defs *~

