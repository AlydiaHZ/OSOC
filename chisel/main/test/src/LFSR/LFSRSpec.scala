package LFSR

import chisel3._
import chisel3.simulator.EphemeralSimulator._
import org.scalatest.freespec.AnyFreeSpec
import org.scalatest.matchers.must.Matchers

class LFSRSpec extends AnyFreeSpec with Matchers {
  "LFSR should generate a pseudo-random sequence" in {
    simulate(new LFSR) { dut =>
      for (_ <- 0 until 4) {
        dut.clock.step(1)
        println(f"LFSR = 0x${dut.io.out.peek().litValue}%02X")
      }
    }
  }
}
