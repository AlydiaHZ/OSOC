package npc

import chisel3._
import chisel3.util._
import npc.core.regfile._
import npc.io.Memory

class top extends Module {
  val mem = Module(new Memory)
  mem.io.clock := clock
  mem.io.reset := reset.asBool

  val rdata = WireInit(0.U(32.W))
  val wdata = WireInit(0.U(32.W))

  mem.io.rlen   := 2.U
  mem.io.raddr := "h80000000".U
  mem.io.ren   := 1.U
  rdata          := mem.io.rdata

  mem.io.wlen   := 2.U
  mem.io.waddr := "h80000000".U
  mem.io.wen   := 1.U
  mem.io.wdata := "h114514".U
}
