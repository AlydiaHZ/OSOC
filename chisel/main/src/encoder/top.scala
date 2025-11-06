package encoder

import chisel3._
import segment.segmentDecoder

class top extends Module {
  val io      = IO(new Bundle {
    val in  = Input(UInt(8.W))
    val hex = Output(Vec(4, UInt(8.W))) // 输出6个数码管信号
  })
  val encoder = Module(new priorityEncoder83)

  encoder.io.in := io.in

  val segs = Seq.fill(4)(Module(new segmentDecoder))
  for (i <- 0 until 3) {
    segs(i).io.b := encoder.io.out(i)
    io.hex(i)    := segs(i).io.h
  }

  segs(3).io.b := encoder.io.en
  io.hex(3)    := segs(3).io.h
}
