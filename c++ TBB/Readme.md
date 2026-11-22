Aggelos Salloufi

How it works?
The program uses recursive backtracking.  
It places one queen in each row and checks which positions are safe.
To make it faster, it uses bitmasks for 1)columns 2)first diagonal 3)second diagonal, so it does not store the whole board.
The parallel part is done with TBB.  
The first row is split into possible queen positions and parallel reduce runs these cases in parallel and adds the partial results together.

Makefile commands:
make all creates the executable named queens_tbb
make clean removes it
