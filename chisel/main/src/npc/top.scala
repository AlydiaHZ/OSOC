package npc

import chisel3._
import npc.core.modules._
import npc.core.regfile._
import npc.utils._

class top extends Module {
  // 顶层模块只用于传输测试数据
  val io = IO(new Bundle {
    val pc   = Output(UInt(32.W))
    val inst = Output(UInt(32.W))
  })

  // pc 模块
  val pc        = RegInit(config.CONFIG_MBASE) // 当前 pc
  val pcStatic  = pc + 4.U                     // 静态 pc
  val pcDynamic = RegInit(config.CONFIG_MBASE) // 动态 pc
  val pcSel     = RegInit(false.B)             // 1: 跳转执行, 0: 顺序执行
  pc := Mux(pcSel, pcDynamic, pcStatic)

  // 取指模块  IFU
  val IFU = Module(new IFU)
  IFU.in.raddr <> pc
  IFU.in.reset := reset.asBool

  // 译指模块  IDU
  val IDU = Module(new IDU)
  IDU.in <> IFU.out

  // 连接寄存器组
  val gpr = Module(new RegisterFile)
  gpr.in.rs1 := IDU.out.rs1
  gpr.in.rs2 := IDU.out.rs2
  gpr.in.rd  := IDU.out.rd
  gpr.in.wen := IDU.flags.isOP || IDU.flags.isOP_IMM || IDU.flags.isLoad || IDU.flags.isJal || IDU.flags.isJalr || IDU.flags.isAuipc || IDU.flags.isLui || IDU.flags.isSystem

  // 执行模块  EXU
  val EXU = Module(new EXU)
  EXU.in.reg <> gpr.out
  EXU.in.flags <> IDU.flags
  EXU.in.pc  := pc
  EXU.in.imm := IDU.out.imm
  pcDynamic  := EXU.out.pcTarget
  pcSel      := EXU.out.pcSel

  // 访存模块  LSU
  val LSU = Module(new LSU)
  LSU.in <> EXU.out.mem

  // 写回模块
  gpr.in.wdata := LSU.out.memData

  // 顶层输出模块
  io.pc   := pc
  io.inst := IFU.out.rdata
}
