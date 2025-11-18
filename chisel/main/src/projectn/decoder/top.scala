package projectn.decoder

import chisel3._

class top extends Module {
  val io        = IO(new Bundle {
    val x  = Input(UInt(2.W))
    val en = Input(Bool())
    val y  = Output(UInt(4.W))
  })
  val decoder24 = Module(new decoder24)

  decoder24.io.x  := io.x
  decoder24.io.en := io.en
  io.y            := decoder24.io.y
}
