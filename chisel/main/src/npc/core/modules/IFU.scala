package npc.core.modules

import chisel3._
import npc.io.InstMemory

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
  val realAddr   = Mux(in.reset, "h80000000".U, in.raddr)

  printf(p"0x${Hexadecimal(realAddr)}\t")

  instMemory.io.raddr := realAddr
  out.rdata        := instMemory.io.rdata
}
