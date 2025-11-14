# Executabil final
EXEC = tema2

# Fișiere sursă
SRC = main.c

# Compilator și flaguri
CC = clang
CFLAGS = -Wall -Wextra -std=c99 -O2

# Ținta implicită
all: $(EXEC)

# Țintă alternativă folosită de unele scripturi de testare
build: $(EXEC)

$(EXEC): $(SRC)
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm -f $(EXEC)

.PHONY: all build clean
