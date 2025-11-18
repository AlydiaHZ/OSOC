package projectn.encoder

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

class encoder83 extends Module {
  val io = IO(new Bundle {
    val in  = Input(UInt(8.W))
    val out = Output(UInt(3.W))
    val en  = Output(Bool())
  })

  io.out := 0.U // 默认输出
  io.en  := io.in.orR
  switch(io.in) {
    is("b00000001".U) { io.out := 0.U }
    is("b00000010".U) { io.out := 1.U }
    is("b00000100".U) { io.out := 2.U }
    is("b00001000".U) { io.out := 3.U }
    is("b00010000".U) { io.out := 4.U }
    is("b00100000".U) { io.out := 5.U }
    is("b01000000".U) { io.out := 6.U }
    is("b10000000".U) { io.out := 7.U }
  }
}

class priorityEncoder83 extends Module {
  val io = IO(new Bundle {
    val in  = Input(UInt(8.W))
    val out = Output(UInt(3.W))
    val en  = Output(Bool())
  })

  io.en  := io.in.orR
  io.out := MuxCase(
    0.U,
    Seq(
      io.in(7) -> 7.U,
      io.in(6) -> 6.U,
      io.in(5) -> 5.U,
      io.in(4) -> 4.U,
      io.in(3) -> 3.U,
      io.in(2) -> 2.U,
      io.in(1) -> 1.U,
      io.in(0) -> 0.U
    )
  )
}
