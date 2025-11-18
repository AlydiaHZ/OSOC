package projectn.FSM

import chisel3._
import chisel3.simulator.EphemeralSimulator._
import org.scalatest.freespec.AnyFreeSpec
import org.scalatest.matchers.must.Matchers

class FSMSpec extends AnyFreeSpec with Matchers {
  "MoolyFSM" in {
    simulate(new FSM) { dut =>
      // 初始复位
      dut.io.rst.poke(true.B)
      dut.clock.step(1)
      dut.io.rst.poke(false.B)

      val inputSeq = Seq(
        false, false, true, true, false, false, false, false, false, true, false, true, true, true, true, false
      )

      for ((in, i) <- inputSeq.zipWithIndex) {
        dut.io.in.poke(in.B)
        dut.clock.step(1)
        val out = dut.io.out.peek().litValue
        println(f"Cycle $i%2d | in=$in%5s | out=$out%2d")
      }
    }
  }
}
