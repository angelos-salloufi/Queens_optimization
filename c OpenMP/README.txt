Aggelos Salloufi

How it Works?
The code uses recursive backtracking. It places one queen in each row and checks which positions are safe. If a position is valid, it continues to the next row. When all queens are placed, one solution is found.

To make it faster, the program uses bitmasks to keep track of used columns and diagonals, instead of storing the whole board.

The parallel part is done with OpenMP. Each possible queen position in the first row is handled in parallel, and at the end all results are added together.

Makefile commands:
make all creates the executable named queens_omp
make clean removes it