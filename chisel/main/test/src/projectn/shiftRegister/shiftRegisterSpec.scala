package projectn.shiftRegister

import chisel3._
import chisel3.simulator.EphemeralSimulator._
import org.scalatest.freespec.AnyFreeSpec
import org.scalatest.matchers.must.Matchers

class shiftRegisterSpec extends AnyFreeSpec with Matchers {
  "shiftRegister" in {
    simulate(new shiftRegister) { dut =>
      // 清零
      dut.io.sel.poke(0)
      dut.clock.step(1)
      dut.io.QOut.expect("b00000000".U)

      // 置数
      dut.io.QIn.poke(3)
      dut.io.sel.poke(1)
      dut.clock.step(1)
      dut.io.QOut.expect("b00000011".U)

      // 逻辑右移
      dut.io.sel.poke(2)
      dut.clock.step(1)
      dut.io.QOut.expect("b00000001".U)

      // 逻辑左移
      dut.io.sel.poke(3)
      dut.clock.step(1)
      dut.io.QOut.expect("b00000010".U)

      // 算术右移
      dut.io.QIn.poke("b10000011".U)
      dut.io.sel.poke(1)
      dut.clock.step(1)
      dut.io.sel.poke(4)
      dut.clock.step(1)
      dut.io.QOut.expect("b11000001".U)

      // 左端串行输入1位值，并行输出8位值
      dut.io.bitIn.poke(0)
      dut.io.sel.poke(4)
      dut.clock.step(1)
      dut.io.QOut.expect("b01100000".U)

      // 循环右移

    }
  }
}
