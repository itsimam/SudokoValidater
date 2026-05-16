CC = gcc
CFLAGS = -Wall -ansi -pedantic -Werror -g

OBJ = main.o readfile.o sort.o
EXEC = oes

$(EXEC): $(OBJ)
	$(CC) $(OBJ) -o $(EXEC) $(CFLAGS) -lpthread

main.o: main.c sort.h readfile.h
	$(CC) -c main.c -o main.o $(CFLAGS)

readfile.o: readfile.c readfile.h
	$(CC) -c readfile.c -o readfile.o $(CFLAGS)

sort.o: sort.c sort.h
	$(CC) -c sort.c -o sort.o $(CFLAGS)

clean:
	rm -f $(EXEC) $(OBJ)


