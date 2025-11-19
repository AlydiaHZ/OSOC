package minirv.core.pc

import chisel3._

class PCIO extends Bundle {
  val nextPC = Input(UInt(32.W))

  val pc = Output(UInt(32.W))
}

class PC extends Module {
  val io = IO(new PCIO)

  // pc 寄存器
  val pc_reg = RegInit(0.U(32.W))

  
}
