package projectn.segment

import chisel3._

class segment(width: Int) extends Module {
  val io = IO(new Bundle {
    val data = Input(UInt((width * 4).W))    // 输入6个BCD码，共24位
    val hex  = Output(Vec(width, UInt(8.W))) // 输出6个数码管信号
  })

  val segs = Seq.fill(width)(Module(new segmentDecoder))

  for (i <- 0 until width) {
    segs(i).io.b := io.data((i + 1) * 4 - 1, i * 4)
    io.hex(i)    := segs(i).io.h
  }
}
