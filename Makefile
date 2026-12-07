CC = gcc
CFLAGS = -Wall -Wextra -std=c99

# le programme principal, on recompile si un .c ou un .h change
crashTech: *.c *.h
	$(CC) $(CFLAGS) *.c -o crashTech

# supprime l'executable
clean:
	rm -f crashTech
