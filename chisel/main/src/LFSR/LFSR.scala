package LFSR

import chisel3._
import chisel3.util.Cat

class LFSR extends Module {
  val io = IO(new Bundle {
    val out = Output(UInt(8.W))
  })
  val lfsr = RegInit(0.U(8.W))
  val flag = RegInit(false.B)

  when(!flag) {
    flag := true.B
    lfsr := 1.U
  }.otherwise {
    val feedback = lfsr(4) ^ lfsr(3) ^ lfsr(2) ^ lfsr(0)
    lfsr := Cat(feedback, lfsr(7, 1))
  }

  io.out := lfsr
}
