package projectn.shiftRegister

import chisel3._
import chisel3.util._

class shiftRegister extends Module {
  val io = IO(new Bundle {
    val QIn   = Input(UInt(8.W))
    val sel   = Input(UInt(3.W))
    val bitIn = Input(UInt(1.W))
    val QOut  = Output(UInt(8.W))
  })

  val shiftReg = RegInit(0.U(8.W))

  shiftReg := MuxLookup(io.sel, 0.U)(
    Seq(
      "b000".U -> 0.U(8.W),                         // 清零
      "b001".U -> io.QIn,                           // 置数
      "b010".U -> Cat(0.U, shiftReg(7, 1)),         // 逻辑右移
      "b011".U -> Cat(shiftReg(6, 0), 0.U),         // 逻辑左移
      "b100".U -> Cat(shiftReg(7), shiftReg(7, 1)), // 算术右移
      "b101".U -> Cat(io.bitIn, shiftReg(7, 1)),    // 左端串行输入1位值，并行输出8位值
      "b110".U -> Cat(shiftReg(0), shiftReg(7, 1)), // 循环右移
      "b111".U -> Cat(shiftReg(6, 0), shiftReg(7))  // 循环左移
    )
  )

  io.QOut := shiftReg
}
