How it works?

The program uses recursive backtracking. It places one queen in each row and checks which positions are safe.

To make the checks faster, it uses bitmasks for columns and diagonals instead of storing the whole board.

The parallel part is done with Scala Futures. Each possible queen position in the first row becomes a separate task. Each task counts its own solutions, and at the end all results are added together.


Makefile commands:

make: creates the executable
make clean: removes the .class files