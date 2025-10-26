package segment

import chisel3._

class top extends Module {
  val io = IO(new Bundle {
    val data = Input(UInt(16.W))       // 输入6个BCD码，共24位
    val hex  = Output(Vec(4, UInt(8.W))) // 输出6个数码管信号
  })

  val segs = Seq.fill(4)(Module(new segment))

  for (i <- 0 until 4) {
    segs(i).io.b := io.data((i + 1) * 4 - 1, i * 4)
    io.hex(i) := segs(i).io.h
  }
}
