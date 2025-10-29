package PS2

import chisel3._
import segment.segmentDecoder

class top extends Module {
  val io = IO(new Bundle {
    val ps2Clk  = Input(Bool())
    val ps2Data = Input(Bool())
    val hexSeg  = Output(Vec(8, UInt(8.W)))
  })

  val segs  = Seq.fill(8)(Module(new segmentDecoder))
  val map   = Module(new KeyCodeMapper)
  val PS2R  = Module(new PS2Receiver)
  val count = RegInit(0.U(8.W))

  PS2R.io.ps2Clk  := io.ps2Clk
  PS2R.io.ps2Data := io.ps2Data
  map.io.scan     := PS2R.io.data

  for (i <- 0 until 8) {
    io.hexSeg(i) := segs(i).io.h
  }

  when((PS2R.io.data === "hf0".U) & PS2R.io.ready) {
    count := count + 1.U
  }

  // 扫描码
  segs.head.io.b := PS2R.io.data(3, 0)
  segs(1).io.b   := PS2R.io.data(7, 4)

  segs(2).io.b := 0.U
  io.hexSeg(2) := "hff".U

  // ASCII码
  segs(3).io.b := map.io.ascii(3, 0)
  segs(4).io.b := map.io.ascii(7, 4)

  segs(5).io.b := 0.U
  io.hexSeg(5) := "hff".U

  // 次数
  segs(6).io.b := count(3, 0)
  segs(7).io.b := count(7, 4)
}
