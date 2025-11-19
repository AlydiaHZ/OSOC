package npc.io

import chisel3._

class ExternalMemoryIO extends Bundle {
  val addr  = Output(UInt(32.W)) // 内存地址
  val wdata = Output(UInt(32.W)) // 写数据
  val rdata = Input(UInt(32.W))  // 读数据
  val wen   = Output(Bool())     // 写使能
}
