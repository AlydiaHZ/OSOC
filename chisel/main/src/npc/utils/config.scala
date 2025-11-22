package npc.utils

import chisel3._

object config extends ChiselEnum {
  val CONFIG_MBASE = "h80000000".U(32.W)
  val CONFIG_DEBUG = false
}