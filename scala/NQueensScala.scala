import scala.concurrent._
import scala.concurrent.duration.Duration
import java.util.concurrent.Executors

object NQueensScala {

  def solve(row: Int, n: Int, columns: Int, diag1: Int, diag2: Int, mask: Int): Long = {
    if (row == n) {
      1L
    } else {
      var count = 0L
      var available = ~(columns | diag1 | diag2) & mask

      while (available != 0) {
        val pos = available & -available
        available -= pos

        count += solve(
          row + 1,
          n,
          columns | pos,
          ((diag1 | pos) << 1) & mask,
          (diag2 | pos) >> 1,
          mask
        )
      }

      count
    }
  }

  def main(args: Array[String]): Unit = {
    if (args.length != 2) {
      println("Usage: scala NQueensScala N THREADS")
      System.exit(1)
    }

    val n = args(0).toInt
    val threads = args(1).toInt

    if (n < 1 || n > 15) {
      println("N must be between 1 and 15")
      System.exit(1)
    }

    if (threads < 1) {
      println("THREADS must be at least 1")
      System.exit(1)
    }

    val mask = (1 << n) - 1

    val pool = Executors.newFixedThreadPool(threads)
    implicit val ec: ExecutionContextExecutorService =
      ExecutionContext.fromExecutorService(pool)

    try {
      val jobs = (0 until n).map { col =>
        Future {
          val pos = 1 << col

          solve(
            1,
            n,
            pos,
            (pos << 1) & mask,
            pos >> 1,
            mask
          )
        }
      }

      val results = Await.result(Future.sequence(jobs), Duration.Inf)
      val total = results.sum

      println(s"N=$n distinct solutions: $total")
    } finally {
      pool.shutdown()
    }
  }
}