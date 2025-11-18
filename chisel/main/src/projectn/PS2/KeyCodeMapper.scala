package projectn.PS2

import chisel3._
import chisel3.util._

class KeyCodeMapper extends Module {
  val io = IO(new Bundle {
    val scan  = Input(UInt(8.W))  // 扫描码输入
    val ascii = Output(UInt(8.W)) // ASCII 输出
  })

  val mapping = Seq(
    // 默认值
    "h0".U  -> "h00".U,

    // 数字键
    "h45".U -> "h30".U,
    "h16".U -> "h31".U,
    "h1E".U -> "h32".U,
    "h26".U -> "h33".U,
    "h25".U -> "h34".U,
    "h2E".U -> "h35".U,
    "h36".U -> "h36".U,
    "h3D".U -> "h37".U,
    "h3E".U -> "h38".U,
    "h46".U -> "h39".U,

    // 字母键
    "h1C".U -> "h41".U, // A
    "h32".U -> "h42".U,
    "h21".U -> "h43".U,
    "h23".U -> "h44".U,
    "h24".U -> "h45".U,
    "h2B".U -> "h46".U,
    "h34".U -> "h47".U,
    "h33".U -> "h48".U,
    "h43".U -> "h49".U,
    "h3B".U -> "h4A".U,
    "h42".U -> "h4B".U,
    "h4B".U -> "h4C".U,
    "h3A".U -> "h4D".U,
    "h31".U -> "h4E".U,
    "h44".U -> "h4F".U,
    "h4D".U -> "h50".U,
    "h15".U -> "h51".U,
    "h2D".U -> "h52".U,
    "h1B".U -> "h53".U,
    "h2C".U -> "h54".U,
    "h3C".U -> "h55".U,
    "h2A".U -> "h56".U,
    "h1D".U -> "h57".U,
    "h22".U -> "h58".U,
    "h35".U -> "h59".U,
    "h1A".U -> "h5A".U
  )

  io.ascii := MuxLookup(io.scan, "h0".U)(mapping)
}
