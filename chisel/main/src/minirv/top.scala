package minirv

import chisel3._
import chisel3.util._
import minirv.core.regfile._

class top extends Module {
  val io = IO(new RegisterFileIO)
  val reg = Module(new RegisterFile)

  io <> reg.io
}