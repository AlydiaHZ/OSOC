package npc.core.module

import chisel3._
import chisel3.util._
import npc.utils.CSRNum._

class CSRRegisterFileInput extends Bundle {
  val num   = Input(UInt(12.W))
  val wdata = Input(UInt(32.W))
  val pc    = Input(UInt(32.W))

  val isEcall = Input(Bool())
  val wen     = Input(Bool())
}

class CSRRegisterFileOutput extends Bundle {
  val rdata = Output(UInt(32.W))
  val mtvec = Output(UInt(32.W))
  val mepc  = Output(UInt(32.W))
}

class CSRRegisterFile extends Module {
  val in  = IO(new CSRRegisterFileInput)
  val out = IO(new CSRRegisterFileOutput)

  val mepc      = RegInit(0.U(32.W))
  val mstatus   = RegInit("h00001800".U(32.W))
  val mcause    = RegInit("h0000000b".U(32.W))
  val mtvec     = RegInit(0.U(32.W))
  val mvendorid = RegInit("h79737978".U(32.W))
  val marchid   = RegInit("h017F2702".U(32.W))
  val mcycle    = RegInit(0.U(32.W))
  val mcycleh   = RegInit(0.U(32.W))

  val cycle = RegInit(0.U(64.W))
  cycle   := cycle + 1.U
  mcycleh := cycle(63, 32)
  mcycle  := cycle(31, 0)

  out.rdata := 0.U(32.W)

  when(in.isEcall) {
    mepc   := in.pc
    mcause := 11.U
  }.elsewhen(in.wen) {
    switch(in.num) {
      is(MEPC) { mepc := in.wdata }
      is(MSTATUS) { mstatus := in.wdata }
      is(MCAUSE) { mcause := in.wdata }
      is(MTVEC) { mtvec := in.wdata; }
      is(MVENDORID) { mvendorid := in.wdata }
      is(MARCHID) { marchid := in.wdata }
    }
  }

  out.rdata := MuxLookup(in.num, 0.U)(
    Seq(
      MEPC      -> mepc,
      MSTATUS   -> mstatus,
      MCAUSE    -> mcause,
      MTVEC     -> mtvec,
      MARCHID   -> marchid,
      MVENDORID -> mvendorid,
      MCYCLE    -> mcycle,
      MCYCLEH   -> mcycleh
    )
  )

  out.mepc  := mepc
  out.mtvec := mtvec
}
