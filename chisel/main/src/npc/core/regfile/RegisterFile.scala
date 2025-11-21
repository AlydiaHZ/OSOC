package npc.core.regfile

import chisel3._
import chisel3.util._

class RegisterFileInput extends Bundle {
  val rs1   = Input(UInt(5.W))
  val rs2   = Input(UInt(5.W))
  val rd    = Input(UInt(5.W))
  val wen   = Input(Bool())
  val wdata = Input(UInt(32.W))
}

class RegisterFileOutput extends Bundle {
  val src1R = Output(UInt(32.W))
  val src2R = Output(UInt(32.W))
}

class RegisterFile extends Module {
  val in  = IO(new RegisterFileInput)
  val out = IO(new RegisterFileOutput)

  // 定义寄存器组
//  val regFile = RegInit(VecInit(Seq.fill(32)(0.U(32.W))))
  val regFile = Mem(32, UInt(32.W))

  // 读取
  out.src1R := Mux(in.rs1 === 0.U, 0.U, regFile(in.rs1))
  out.src2R := Mux(in.rs2 === 0.U, 0.U, regFile(in.rs2))

  // 写入
  when(in.wen && in.rd =/= 0.U) {
    regFile(in.rd) := in.wdata
  }
}
