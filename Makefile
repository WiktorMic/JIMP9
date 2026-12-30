all: bin
	gcc -Wall -lm --pedantic src/*.c -o bin/gauss

bin:
	mkdir bin

test: all
	bin/gauss dane/A dane/b
	bin/gauss dane/A2 dane/b2
	-bin/gauss dane/A3 dane/b3
	bin/gauss dane/A4 dane/b4
	bin/gauss dane/A5 dane/b5
