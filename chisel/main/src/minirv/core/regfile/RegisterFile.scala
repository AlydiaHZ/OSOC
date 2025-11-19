package minirv.core.regfile

import chisel3._
import chisel3.util._

class RegisterFileIO(ADDR_WIDTH: Int = 4, DATA_WIDTH: Int = 32) extends Bundle {
  val rs1   = Input(UInt(ADDR_WIDTH.W))
  val rs2   = Input(UInt(ADDR_WIDTH.W))
  val src1R = Output(UInt(DATA_WIDTH.W))
  val src2R = Output(UInt(DATA_WIDTH.W))

  val rd    = Input(UInt(ADDR_WIDTH.W))
  val wdata = Input(UInt(DATA_WIDTH.W))
  val wen   = Input(Bool())
}

class RegisterFile(ADDR_WIDTH: Int = 32, DATA_WIDTH: Int = 32) extends Module {
  val io = IO(new RegisterFileIO(log2Ceil(ADDR_WIDTH), DATA_WIDTH))

  // 定义寄存器组
  val reg_file = RegInit(VecInit(Seq.fill(ADDR_WIDTH)(0.U(DATA_WIDTH.W))))

  // 读取
  io.src1R := Mux(io.rs1 === 0.U, 0.U, reg_file(io.rs1))
  io.src2R := Mux(io.rs2 === 0.U, 0.U, reg_file(io.rs2))

  // 写入
  when(io.wen && io.rd =/= 0.U) {
    reg_file(io.rd) := io.wdata
  }
}
