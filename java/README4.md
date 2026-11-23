How the code works

The program uses recursive backtracking. It places one queen in each row and checks which positions are safe.

To make it faster, it uses bitmasks for columns and diagonals instead of storing the whole board.

The parallel part is done with Java threads. Each thread takes one possible queen position from the first row, continues the recursive search for that branch, and counts its own solutions. At the end, all partial results are added to the global total.

Compile:

make compiles the program
make run runs an example
make clean removes the .class files