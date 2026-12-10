
CC = gcc
CFLAGS = -Wall -Wextra -std=c99
crashTech: *.c *.h
	$(CC) $(CFLAGS) *.c -o crashTech
clean:
	rm -f crashTech
