CC = gcc
CFLAGS = -O3 -Wall -Wextra -pthread
TARGET = queens
SRC = queens.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)
