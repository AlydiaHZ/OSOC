package npc.core.pipelines

import chisel3._
import chisel3.util._
import chisel3.util.MuxLookup
import npc.core.module.DataMemory
import npc.utils.config

class LSUOutput extends Bundle {
  val memData = Output(UInt(32.W))
}

class LSU extends Module {
  val in  = IO(Flipped(new EXUMemOutput))
  val out = IO(new LSUOutput)

  val dataMemory = Module(new DataMemory)
  dataMemory.io.clock := clock
  dataMemory.io.reset := reset
  dataMemory.io.addr  := Mux(in.memRead || in.memWrite, in.memAddr, config.CONFIG_MBASE)
  dataMemory.io.wdata := in.memData
  dataMemory.io.len   := in.memLen
  dataMemory.io.ren   := in.memRead
  dataMemory.io.wen   := in.memWrite

  val raw = Wire(UInt(32.W))
  raw := 0.U
  when(in.memRead) {
    raw := dataMemory.io.rdata
  }

  val rdata = Wire(UInt(32.W))

  rdata       := MuxLookup(in.memLen, raw)(
    Seq(
      0.U -> Mux(in.memSign, raw(7, 0).asSInt.pad(32).asUInt, raw(7, 0).zext.asUInt),
      1.U -> Mux(in.memSign, raw(15, 0).asSInt.pad(32).asUInt, raw(15, 0).zext.asUInt),
      2.U -> raw
    )
  )
  out.memData := rdata
}
