TARGETS = \
	 morse-encode \
	 morse-decode
OBJS = \
       file-utils.o \
       morse.o \
       main.o

CC = gcc 
CFLAGS = -std=c2x -g -Wall
LDFLAGS = 

all: 		$(TARGETS) 

morse-encode: 	$(OBJS) 
		$(CC) $(OBJS) $(LDFLAGS) -o $@ 

morse-decode: 	morse-encode 
		ln -s -f $< $@ 

.PHONY: 	clean 
clean: 		
		rm -f *~ *.o $(TARGETS) 

file-utils.o: 	file-utils.c file-utils.h

morse.o: 	morse.c morse.h inlines.h 

main.o: 	main.c file-utils.h morse.h 

