package projectn.PS2

import chisel3._
import chisel3.simulator.EphemeralSimulator._
import org.scalatest.freespec.AnyFreeSpec
import org.scalatest.matchers.must.Matchers

class PS2Spec extends AnyFreeSpec with Matchers {
  "PS2Transmitter" in {
    simulate(new PS2Transmitter)(dut => {

      def testPS2Transmitter(dataByte: Int): Unit = {
        println(f"bit\texpect\tgot")
        dut.io.sendEn.poke(true.B)
        dut.io.data.poke(dataByte.U)
        dut.io.ps2Clk.poke(true.B)
        dut.clock.step(1)

        val dataBits  = (0 until 8).map(i => (dataByte >> i) & 1)
        val parityBit = dataBits.sum % 2 != 0
        val frameBits = Seq(0) ++ dataBits ++ Seq(if (parityBit) 1 else 0) ++ Seq(1)

        for ((bit, idx) <- frameBits.zipWithIndex) {
          dut.io.ps2Clk.poke(true.B)
          dut.clock.step(1)
          dut.io.ps2Clk.poke(false.B)
          dut.clock.step(1)
          println(f"$idx  \t$bit\t${dut.io.ps2Data.peek().litValue}")
        }
        dut.io.sendEn.poke(false.B)
      }

      testPS2Transmitter(0xff)
      dut.io.ps2Clk.poke(true.B)
      dut.clock.step(1)
      dut.io.ps2Clk.poke(false.B)
      dut.clock.step(1)
      println(f"${dut.io.ps2Data.peek().litValue}")
      testPS2Transmitter(0x00)
      testPS2Transmitter(0x1c)
    })
  }

  "PS2Receiver" in {
    simulate(new PS2Receiver)(dut => {
      println("expect\tgot")
      dut.io.ps2Clk.poke(true.B)
      dut.io.ps2Data.poke(true.B)
      dut.clock.step(100)

      def testPS2Receiver(dataByte: Int): Unit = {
        val dataBits  = (0 until 8).map(i => (dataByte >> i) & 1)
        val parity    = if (dataBits.sum % 2 == 0) 1 else 0
        val frameBits = Seq(0) ++ dataBits ++ Seq(parity) ++ Seq(1)

        for (bit <- frameBits) {
          dut.io.ps2Data.poke(bit.B)
          dut.io.ps2Clk.poke(true.B)
          dut.clock.step(1)
          dut.io.ps2Clk.poke(false.B)
          dut.clock.step(1)
          if (dut.io.ready.peek().litValue == 1) println(f"0x$dataByte%02X\t0x${dut.io.data.peek().litValue}%02X")
        }
      }
      testPS2Receiver(0xff)
      testPS2Receiver(0x00)
      testPS2Receiver(0x1c)
    })
  }

  "PS2 Transmitter -> Receiver" in {
    simulate(new Module {
      val io = IO(new Bundle {
        val dataIn  = Input(UInt(8.W))
        val dataEn  = Input(Bool())
        val dataOut = Output(UInt(8.W))
        val ready   = Output(UInt(8.W))
      })

      val tx = Module(new PS2Transmitter)
      val rx = Module(new PS2Receiver)

      val ps2Clk = RegInit(true.B)

      tx.io.sendEn  := io.dataEn
      tx.io.data    := io.dataIn
      tx.io.ps2Clk  := ps2Clk
      rx.io.ps2Clk  := ps2Clk
      rx.io.ps2Data := tx.io.ps2Data

      io.dataOut := rx.io.data
      io.ready   := rx.io.ready

      val clkToggle = RegInit(true.B)
      clkToggle := ~clkToggle
      ps2Clk    := clkToggle
    }) { dut =>
      val dataByte = 0x1c

      dut.io.dataIn.poke(dataByte)
      dut.io.dataEn.poke(true.B)
      dut.clock.step(30)

      println(f"expect 0x$dataByte%02X, got 0x${dut.io.dataOut.peek().litValue.toInt}%02X")
    }
  }
}
