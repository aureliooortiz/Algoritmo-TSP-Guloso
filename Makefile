CC     	= gcc
CFLAGS 	= -std=c11
LFLAGS 	= -g -Wall -Wextra -Werror

OBJ 	= lista.o grafo.o main.o
PROG 	= main
HEADERS = lista.h grafo.h

.PHONY: clean purge all

%.o: %.c $(HEADERS)
	$(CC) -c $(CFLAGS) $<

$(PROG): $(OBJ)
	$(CC) -o $@ $^ $(LFLAGS)

clean:
	@rm -f *~ *.bak

purge:   clean
	@rm -rf bin obj *.layout *.depend
	@rm -f *.dat *.o core a.out
	@rm -f $(PROG)
