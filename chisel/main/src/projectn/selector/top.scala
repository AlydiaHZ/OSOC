package projectn.selector

import chisel3._

class top extends Module{
  val io = IO(new Bundle {
    val a = Input(UInt(1.W))
    val b = Input(UInt(1.W))
    val s = Input(UInt(1.W))
    val y = Output(UInt(1.W))
  })

  val mux = Module(new mux21e)
  mux.io.a := io.a
  mux.io.b := io.b
  mux.io.s := io.s
  io.y       := mux.io.y
}
