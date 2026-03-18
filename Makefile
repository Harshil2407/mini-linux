CC=gcc
CFLAGS=-Wall

all: myOS

myOS: main.o parser.o executor.o builtins.o process.o signals.o autocomplete.o compare.o
	$(CC) $(CFLAGS) -o myOS main.o parser.o executor.o builtins.o process.o signals.o autocomplete.o compare.o -lreadline -lpthread

main.o: main.c
	$(CC) $(CFLAGS) -c main.c

parser.o: parser.c
	$(CC) $(CFLAGS) -c parser.c

executor.o: executor.c
	$(CC) $(CFLAGS) -c executor.c

builtins.o: builtins.c
	$(CC) $(CFLAGS) -c builtins.c

process.o: process.c
	$(CC) $(CFLAGS) -c process.c

signals.o: signals.c
	$(CC) $(CFLAGS) -c signals.c

autocomplete.o: autocomplete.c
	$(CC) $(CFLAGS) -c autocomplete.c

compare.o: compare.c
	$(CC) $(CFLAGS) -c compare.c

clean:
	rm -f *.o myOS
