CFLAGS = -std=c99 -Wall -Wextra

build:
	gcc $(CFLAGS) -o tema1 tema1.c utils.c

run:
	./tema1
	
clean:
	rm -f tema1

