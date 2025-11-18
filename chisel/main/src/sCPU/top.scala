package sCPU

import chisel3._
import projectn.segment

class top extends Module {
  val io = IO(new Bundle {
    val hexSeg = Output(Vec(2, UInt(8.W)))
  })

  val sCPU = Module(new sCPU)
  val segs = Seq.fill(2)(Module(new segment.segmentDecoder))

  segs.head.io.b := sCPU.io.result(3, 0)
  segs(1).io.b   := sCPU.io.result(7, 4)

  for (i <- 0 until 2) {
    io.hexSeg(i) := segs(i).io.h
  }
}
