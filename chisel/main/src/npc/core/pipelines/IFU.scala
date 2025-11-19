package npc.core.pipelines

import chisel3._
import chisel3.util._

class IFUIO extends Bundle {
  val pc = Input(UInt(32.W))

}

class IFU {}
