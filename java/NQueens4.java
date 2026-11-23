public class NQueens {
    private final int n;
    private final int threads;
    private final int mask;

    private int nextTask = 0;
    private long total = 0;

    public NQueens(int n, int threads) {
        this.n = n;
        this.threads = threads;
        this.mask = (1 << n) - 1;
    }

    private long solve(int row, int columns, int diag1, int diag2) {
        if (row == n) {
            return 1L;
        }

        long count = 0L;
        int available = ~(columns | diag1 | diag2) & mask;

        while (available != 0) {
            int pos = available & -available;
            available -= pos;

            count += solve(row + 1,
                           columns | pos,
                           ((diag1 | pos) << 1) & mask,
                           (diag2 | pos) >> 1);
        }

        return count;
    }

    private synchronized int getNextTask() {
        if (nextTask >= n) {
            return -1;
        }
        return nextTask++;
    }

    private synchronized void addToTotal(long value) {
        total += value;
    }

    private class Worker extends Thread {
        @Override
        public void run() {
            long localCount = 0L;

            while (true) {
                int col = getNextTask();
                if (col == -1) {
                    break;
                }

                int pos = 1 << col;
                localCount += solve(1,
                                    pos,
                                    (pos << 1) & mask,
                                    pos >> 1);
            }

            addToTotal(localCount);
        }
    }

    public long solveParallel() throws InterruptedException {
        Worker[] workers = new Worker[threads];

        for (int i = 0; i < threads; i++) {
            workers[i] = new Worker();
            workers[i].start();
        }

        for (int i = 0; i < threads; i++) {
            workers[i].join();
        }

        return total;
    }

    public static void main(String[] args) {
        if (args.length != 2) {
            System.out.println("Usage: java NQueens N THREADS");
            return;
        }

        int n = Integer.parseInt(args[0]);
        int threads = Integer.parseInt(args[1]);

        if (n < 1 || n > 15) {
            System.out.println("N must be between 1 and 15");
            return;
        }

        if (threads < 1) {
            System.out.println("THREADS must be at least 1");
            return;
        }

        try {
            NQueens solver = new NQueens(n, threads);
            long result = solver.solveParallel();
            System.out.println("N=" + n + " distinct solutions: " + result);
        } catch (InterruptedException e) {
            System.out.println("Execution interrupted");
            Thread.currentThread().interrupt();
        }
    }
}
