CC = gcc
CFLAGS = -O2 -fopenmp
TARGET = queens_omp
SRC = queens_omp.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)