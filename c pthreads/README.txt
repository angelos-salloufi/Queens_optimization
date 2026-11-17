Aggelos Salloufi

How it works?
Queens are placed one row at a time. For each row, the algorithm calculates which columns are safe by tracking used columns, main diagonals, and secondary diagonals using bitmasks. This allows quick conflict checks using bit operations.

Parallelism is achieved with pthreads. Each possible placement of the queen in the first row is treated as an independent task. Threads take tasks, run the recursive search for that starting position, and count the valid solutions.

Each thread keeps a local count, and the results are added to the global total using a mutex to ensure thread safety.

Makefile commands:
make all creates the executable named queens
make clean removes it
