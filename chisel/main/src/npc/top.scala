package npc

import chisel3._
import chisel3.util._
import npc.core.regfile._

class top extends Module {
  val io = IO(new RegisterFileIO)
  val reg = Module(new RegisterFile)

  io <> reg.io
}