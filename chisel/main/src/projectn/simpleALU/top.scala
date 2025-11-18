package projectn.simpleALU

import chisel3._
import projectn.segment

class top extends Module {
  val io = IO(new Bundle {
    val A        = Input(SInt(4.W))
    val B        = Input(SInt(4.W))
    val sel      = Input(UInt(3.W))
    val zero     = Output(Bool())
    val carry    = Output(Bool())
    val overflow = Output(Bool())
    val hexSeg   = Output(Vec(8, UInt(8.W)))
  })

  val segs = Seq.fill(8)(Module(new segment.segmentDecoder))

  for (i <- 0 until 8) {
    segs(i).io.b := 0.U
    io.hexSeg(i) := "hff".U
  }

  val simpleALU = Module(new simpleALU(4))
  simpleALU.io.A   := io.A
  simpleALU.io.B   := io.B
  simpleALU.io.sel := io.sel
  segs.head.io.b   := Mux(simpleALU.io.result(3), ~(simpleALU.io.result.asUInt - 1.U), simpleALU.io.result.asUInt)
  io.hexSeg(1)     := Mux(simpleALU.io.result(3), "hfd".U, "hff".U) // 答案符号位
  io.hexSeg(0)     := segs.head.io.h
  io.zero          := simpleALU.io.zero
  io.carry         := simpleALU.io.carry
  io.overflow      := simpleALU.io.overflow
}

// 0 0000
// 1 0001
// 2 0010
// 3 0011
// 4 0100
// 5 0101
// 6 0110
// 7 0111
//-8 1000
//-7 1001
//-6 1010
//-5 1011
//-4 1100
//-3 1101
//-2 1110
//-1 1111
