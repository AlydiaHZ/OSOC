package simpleALU

import chisel3._

class top extends Module {
  val io = IO(new Bundle {
    val A        = Input(SInt(32.W))
    val B        = Input(SInt(32.W))
    val sel      = Input(UInt(3.W))
    val result   = Output(SInt(32.W))
    val zero     = Output(Bool())
    val carry    = Output(Bool())
    val overflow = Output(Bool())
  })

  val simpleALU = Module(new simpleALU)
  simpleALU.io.A   := io.A
  simpleALU.io.B   := io.B
  simpleALU.io.sel := io.sel
  io.result        := simpleALU.io.result
  io.zero          := simpleALU.io.zero
  io.carry         := simpleALU.io.carry
  io.overflow      := simpleALU.io.overflow
}
