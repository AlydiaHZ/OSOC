package npc.utils

import chisel3._

object config extends ChiselEnum {
  val CONFIG_MBASE = "h80000000".U(32.W)
}

object ALUOp extends ChiselEnum {
  val ADD, // add
  SUB,     // sub
  AND,     // and
  OR,      // or
  XOR,     // xor
  SLL,     // shift left logical
  SRL,     // shift right logical
  SRA,     // shift right arithmetic
  SLT,     // set on less than
  SLTU     // set on less than unsigned
  = Value
}
