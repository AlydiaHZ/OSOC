package projectn.segment

import chisel3._

class top extends Module {
  val io      = IO(new Bundle {
    val data = Input(UInt(16.W))         // 输入6个BCD码，共24位
    val hex  = Output(Vec(4, UInt(8.W))) // 输出6个数码管信号
  })
  val decoder = Module(new segment(4))

  decoder.io.data := io.data
  io.hex          := decoder.io.hex
}
