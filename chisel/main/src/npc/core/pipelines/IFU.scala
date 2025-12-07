package npc.core.pipelines

import chisel3._
import npc.core.module.InstMemory
import npc.utils.config

class IFUInput extends Bundle {
  val raddr = Input(UInt(32.W))
  val reset = Input(Bool())
}

class IFUOutput extends Bundle {
  val rdata = Output(UInt(32.W))
}

class IFU extends Module {
  val in  = IO(new IFUInput)
  val out = IO(new IFUOutput)

  val instMemory = Module(new InstMemory)
  val realAddr   = Mux(in.reset, config.CONFIG_MBASE, in.raddr)

  instMemory.io.raddr := realAddr
  out.rdata           := instMemory.io.rdata
}
