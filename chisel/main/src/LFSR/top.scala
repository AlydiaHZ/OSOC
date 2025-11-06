package LFSR

import chisel3._
import segment.segmentDecoder

class top extends Module {
  val io   = IO(new Bundle {
    val btn = Input(Bool())
    val hex = Output(Vec(2, UInt(8.W)))
  })
  val lfsr = Module(new LFSR)
  val segs = Seq.fill(2)(Module(new segmentDecoder))

  lfsr.io.btn := io.btn

  for (i <- 0 until 2) {
    segs(i).io.b := lfsr.io.out((i + 1) * 4 - 1, i * 4)
    io.hex(i)    := segs(i).io.h
  }
}
