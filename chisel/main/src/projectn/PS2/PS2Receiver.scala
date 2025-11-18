package projectn.PS2

import chisel3._
import chisel3.util._

// 信号接收端
class PS2Receiver extends Module {
  val io = IO(new Bundle {
    val ps2Clk    = Input(Bool())     // PS/2 接收时钟
    val ps2Data   = Input(Bool())     // PS/2 接收数据
    val data      = Output(UInt(8.W)) // 接收的数据(扫描码)
    val ready     = Output(Bool())    // 接收完成
    val receiving = Output(Bool())    // 正在接收
  })

  val prevClk     = RegNext(io.ps2Clk)
  val fallingEdge = prevClk && !io.ps2Clk // 下降沿

  val bitCount  = RegInit(0.U(4.W)) // 计数器
  val shiftReg  = RegInit(0.U(8.W)) // 移位寄存器
  val receiving = RegInit(false.B)  // 正在接收
  val parityBit = RegInit(false.B)  // 奇校验位
  val readyReg  = RegInit(false.B)  // 接收标识位

  io.data      := shiftReg
  io.ready     := readyReg
  io.receiving := receiving
  readyReg     := false.B

  when(!receiving && io.ps2Data === false.B) {
    // 开始位
    receiving := true.B
    bitCount  := 0.U
    parityBit := 0.U
  }.elsewhen(receiving && fallingEdge) {
    // 接收数据
    bitCount := bitCount + 1.U

    switch(bitCount) {
      is(0.U) {}
      is(1.U, 2.U, 3.U, 4.U, 5.U, 6.U, 7.U, 8.U) {
        shiftReg  := Cat(io.ps2Data, shiftReg(7, 1))
        parityBit := parityBit ^ io.ps2Data
      }
      is(9.U) {}
      is(10.U) {
        // 结束位
        printf(p"receive: 0x${Hexadecimal(io.data)}\n")
        receiving := false.B
        readyReg  := true.B
      }
    }
  }
}
