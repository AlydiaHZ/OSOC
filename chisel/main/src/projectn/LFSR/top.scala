package projectn.LFSR

import chisel3._
import projectn.segment.segmentDecoder

class top extends Module {
  val io   = IO(new Bundle {
    val btn    = Input(Bool())
    val hexSeg = Output(Vec(8, UInt(8.W)))
  })
  val lfsr = Module(new LFSR)
  val segs = Seq.fill(8)(Module(new segmentDecoder))

  lfsr.io.btn := io.btn

  for (i <- 2 until 8) {
    segs(i).io.b := 0.U
    io.hexSeg(i) := "hff".U
  }

  for (i <- 0 until 2) {
    segs(i).io.b := lfsr.io.out((i + 1) * 4 - 1, i * 4)
    io.hexSeg(i) := segs(i).io.h
  }
}
