all: app

app: track.o main.o
	gcc track.o main.o -o app

track.o: track.c track.h
	gcc -c track.c

main.o: main.c track.h
	gcc -c main.c

clean:
	rm -f *.o app
