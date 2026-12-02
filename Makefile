CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -Iinclude

# les fichiers du programme, on rajoutera year.c, age.c et crash.c etc au fur et a mesure
SRC = src/main.c src/csv.c src/error.c

# le programme principal, on recompile si un .c ou un .h change
crashTech: src/*.c include/*.h
	$(CC) $(CFLAGS) src/*.c -o crashTech

# le petit programme de test du module csv
test_csv: src/csv.c src/error.c tests/test_csv.c include/*.h
	$(CC) $(CFLAGS) src/csv.c src/error.c tests/test_csv.c -o test_csv

# supprime les executables
clean:
	rm -f crashTech test_csv
