package projectn.encoder

import chisel3._
import projectn.segment.segmentDecoder

class top extends Module {
  val io      = IO(new Bundle {
    val in     = Input(UInt(8.W))
    val hexSeg = Output(Vec(8, UInt(8.W)))
    val out    = Output(UInt(3.W))
    val en     = Output(Bool())
  })
  val encoder = Module(new priorityEncoder83)
  val segs    = Seq.fill(8)(Module(new segmentDecoder))

  for (i <- 0 until 8) {
    segs(i).io.b := 0.U
    io.hexSeg(i) := "hff".U
  }

  encoder.io.in  := io.in
  segs.head.io.b := encoder.io.out
  io.hexSeg(0)   := segs.head.io.h
  io.out         := encoder.io.out
  io.en          := encoder.io.en
}
