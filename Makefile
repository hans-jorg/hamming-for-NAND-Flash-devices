PROGNAME=hamming2d
CC=gcc
CFLAGS=-Wall -g
LDFLAGS=
LDLIBS=-lm
SRCS=hamming2d.c
OBJS=$(SRCS:.c=.o)


default: $(PROGNAME)

$(PROGNAME): $(OBJS)
	$(CC) -o $(PROGNAME) $(CFLAGS) $(LDFLAGS) $(OBJS) $(LDLIBS)


clean:
	-rm -f $(PROGNAME) *.o

run: ./$(PROGNAME)
	./$(PROGNAME)

# Additional dependencies 
# They can be generated automatically using
# "-MT hamming2d  -MMD -MP -MF file.d" compilation parameters that 
# generates a file named file.d. It can be later included using 
# the make "include <file>.d command
