
CC = gcc
CFLAGS = -Wall -Wextra -std=c99
SRC = main.c csv.c year.c age.c
crashTech: *.c *.h
	$(CC) $(CFLAGS) *.c -o crashTech
clean:
	rm -f crashTech
