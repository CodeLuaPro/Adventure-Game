CC = gcc
LD = gcc
CFLAGS = -g -Wall
LFLAGS = -lm -s
RM = /bin/rm -f

OBJ = main.o utils.o map.o input.o enemies.o
EXEC = escape

$(EXEC): $(OBJ)
	$(LD) $(LFLAGS) $(OBJ) -o $(EXEC)

# meta-rule for compiling any C source file
%.o: %.c
	$(CC) $(CFLAGS) -c $<

# define the list of source files
SRCS = main.c utils.c map.c input.c enemies.c

# build dependency list
depend:
	$(RM) .depend
	makedepend -f- -- $(CFLAGS) -- $(SRCS) > .depend

-include .depend

clean:
	$(RM) $(OBJ) $(EXEC) .depend