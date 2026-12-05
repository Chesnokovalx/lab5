all: app

app: main.o track.o
	gcc -o app main.o track.o

main.o: main.c track.h
	gcc -c main.c

track.o: track.c track.h
	gcc -c track.c

run: app
	./app

clean:
	rm -f main.o track.o app
