all:
	gcc -Wall main.c match.c -o program

clean:
	rm -f program program.exe

