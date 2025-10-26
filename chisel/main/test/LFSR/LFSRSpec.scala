package LFSR

import chiseltest._
import org.scalatest.freespec.AnyFreeSpec

class LFSRSpec extends AnyFreeSpec with ChiselScalatestTester {

  "LFSR should generate a pseudo-random sequence" in {
    test(new LFSR) { dut =>
      val seen = scala.collection.mutable.Set[Int]()

      // LFSR 8位最多有 2^8 - 1 = 255 种非零状态
      for (_ <- 0 until 300) {
        val outVal = dut.io.out.peek().litValue.toInt
        println(f"Cycle: ${seen.size}%3d | LFSR = 0x$outVal%02X")
        seen += outVal
        dut.clock.step(1)
      }

      // 验证至少有一定数量的不同状态（排除早期卡死）
      assert(seen.size > 200, s"LFSR 序列太短，仅有 ${seen.size} 种状态")
    }
  }
}
