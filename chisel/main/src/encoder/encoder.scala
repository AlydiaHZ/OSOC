package encoder

import chisel3._
import chisel3.util._

class encoder42 extends Module {
  val io = IO(new Bundle {
    val x  = Input(UInt(4.W))
    val en = Input(Bool())
    val y  = Output(UInt(2.W))
  })

  io.y := 0.U

  when(io.en) {
    io.y := MuxLookup(io.x, 0.U)(
      Seq(
        "b0001".U -> 0.U,
        "b0010".U -> 1.U,
        "b0100".U -> 2.U,
        "b1000".U -> 3.U
      )
    )
  }
}