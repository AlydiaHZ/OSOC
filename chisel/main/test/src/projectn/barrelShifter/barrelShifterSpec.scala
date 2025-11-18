package projectn.barrelShifter

import chisel3._
import chisel3.simulator.EphemeralSimulator._
import org.scalatest.freespec.AnyFreeSpec
import org.scalatest.matchers.must.Matchers

class barrelShifterSpec extends AnyFreeSpec with Matchers {
  "barrelShifter_v2" in {
    simulate(new barrelShifter_v2(8, 3)) { dut =>
      def shiftAndCheck(
        QIn:         Int,
        shiftAmount: Int,
        dir:         Boolean,
        op:          Boolean,
        expectVal:   Int
      ): Unit = {
        dut.io.QIn.poke(QIn.U)
        dut.io.shiftAmount.poke(shiftAmount.U)
        dut.io.shiftDirection.poke(dir.B)
        dut.io.shiftOperation.poke(op.B)

        val outVal = dut.io.QOut.peek().litValue.toInt

        println(
          f"${if (op) "算术" else "逻辑"}${if (dir) "左" else "右"}${shiftAmount}移 " +
            f"QIn=0x$QIn%02X " +
            f"QOut=0x$outVal%02X (expect=0x$expectVal%02X)"
        )

        dut.io.QOut.expect(expectVal.U)
      }

      // 逻辑左移
      shiftAndCheck(QIn = 0x12, shiftAmount = 1, dir = true, op = false, expectVal = 0x24)
      shiftAndCheck(QIn = 0x12, shiftAmount = 2, dir = true, op = false, expectVal = 0x48)

      // 逻辑右移
      shiftAndCheck(QIn = 0x80, shiftAmount = 1, dir = false, op = false, expectVal = 0x40)
      shiftAndCheck(QIn = 0xf0, shiftAmount = 4, dir = false, op = false, expectVal = 0x0f)

      // 算术右移
      shiftAndCheck(QIn = 0xf2, shiftAmount = 1, dir = false, op = true, expectVal = 0xf9)
      shiftAndCheck(QIn = 0xe0, shiftAmount = 3, dir = false, op = true, expectVal = 0xfc)
    }
  }

  "barrelShifter_v1" in {
    simulate(new barrelShifter_v1(8, 3)) { dut =>
      def shiftAndCheck(
                         QIn:         Int,
                         shiftAmount: Int,
                         dir:         Boolean,
                         op:          Boolean,
                         expectVal:   Int
                       ): Unit = {
        dut.io.QIn.poke(QIn.U)
        dut.io.shiftAmount.poke(shiftAmount.U)
        dut.io.shiftDirection.poke(dir.B)
        dut.io.shiftOperation.poke(op.B)

        val outVal = dut.io.QOut.peek().litValue.toInt

        println(
          f"${if (op) "算术" else "逻辑"}${if (dir) "左" else "右"}${shiftAmount}移 " +
            f"QIn=0x$QIn%02X " +
            f"QOut=0x$outVal%02X (expect=0x$expectVal%02X)"
        )

        dut.io.QOut.expect(expectVal.U)
      }

      // 逻辑左移
      shiftAndCheck(QIn = 0x12, shiftAmount = 1, dir = true, op = false, expectVal = 0x24)
      shiftAndCheck(QIn = 0x12, shiftAmount = 2, dir = true, op = false, expectVal = 0x48)

      // 逻辑右移
      shiftAndCheck(QIn = 0x80, shiftAmount = 1, dir = false, op = false, expectVal = 0x40)
      shiftAndCheck(QIn = 0xf0, shiftAmount = 4, dir = false, op = false, expectVal = 0x0f)

      // 算术右移
      shiftAndCheck(QIn = 0xf2, shiftAmount = 1, dir = false, op = true, expectVal = 0xf9)
      shiftAndCheck(QIn = 0xe0, shiftAmount = 3, dir = false, op = true, expectVal = 0xfc)
    }
  }
}
