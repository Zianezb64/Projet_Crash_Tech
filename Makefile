CC = gcc
CFLAGS = -Wall -Wextra -std=c99
SRC = main.c csv.c year.c age.c crash_data.c

crashTech: $(SRC) *.h
	$(CC) $(CFLAGS) $(SRC) -o crashTech

clean:
	rm -f crashTech
