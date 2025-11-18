package projectn.PS2

import chisel3._
import chisel3.util._

// 信号发送端
class PS2Transmitter extends Module {
  val io          = IO(new Bundle {
    val data    = Input(UInt(8.W)) // 发送的数据(扫描码)
    val sendEn  = Input(Bool())    // 发送使能
    val ps2Clk  = Input(Bool())    // PS/2 时钟
    val ps2Data = Output(Bool())   // PS/2 发送数据
  })
  val prevClk     = RegNext(io.ps2Clk)
  val fallingEdge = prevClk && !io.ps2Clk // 下降沿

  val bitCount  = RegInit(0.U(4.W)) // 计数器
  val shiftReg  = RegInit(0.U(8.W)) // 移位寄存器
  val sending   = RegInit(false.B)  // 正在发送
  val parityBit = RegInit(0.U)      // 奇校验位
  val dataBit   = RegInit(true.B)   // 当前发送位

  io.ps2Data := dataBit

  when(!sending && !io.sendEn) {
    dataBit := true.B
  }

  when(!sending && io.sendEn) {
    sending   := true.B
    shiftReg  := io.data
    parityBit := io.data.xorR
    bitCount  := 0.U
  }.elsewhen(sending && fallingEdge) {
    bitCount := bitCount + 1.U
    switch(bitCount) {
      is(0.U) { dataBit := false.B } // 起始位
      is(1.U, 2.U, 3.U, 4.U, 5.U, 6.U, 7.U, 8.U) {
        // 数据位
        dataBit  := shiftReg(0)
        shiftReg := Cat(0.U, shiftReg(7, 1))
      }
      is(9.U) { dataBit := parityBit } // 奇校验
      is(10.U) {
        // 结束位
        dataBit := true.B
        sending := false.B
      }
    }
  }
}