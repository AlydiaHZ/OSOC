package npc.core.pc

import chisel3._

class PCIO extends Bundle {
  val dynamicPC = Input(UInt(32.W))
  val pcSel     = Input(Bool()) // 1: 跳转 0: 顺序
  val pc        = Output(UInt(32.W))
}

class PC extends Module {
  val io = IO(new PCIO)

  // pc 寄存器
  val pcReg = RegInit(0.U(32.W))

  val pcNext = Mux(io.pcSel, io.dynamicPC, pcReg + 4.U)

  pcReg := pcNext

  io.pc := pcReg
}
