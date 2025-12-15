package npc.utils

import chisel3._

object config extends ChiselEnum {
  val CONFIG_MBASE = "h80000000".U(32.W)
}

object AluOp extends ChiselEnum {
  val ADD, // +  s:add addi  u:lui auipc jal jalr
  SUB,     // -  s:sub
  LL,      // <<             u:sll slli
  LT,      // <  s:slt slti  u:sltu sltiu
  XOR,     // ^              u:xor xori
  RL,      // >> s:sra srai  u:srl srli
  OR,      // |              u:or  ori
  AND,     // &              u:and andi
  NONE = Value
}

object brOption extends ChiselEnum {
  val BEQ  = "b000".U // === beq
  val BNE  = "b001".U // =/= bne
  val BLT  = "b100".U //  <  blt
  val BGE  = "b101".U //  >= bge
  val BLTU = "b110".U //  <  bltu
  val BGEU = "b111".U //  >= bgeU
}

object CSRNum extends ChiselEnum {
  val MSTATUS   = "h300".U
  val MTVEC     = "h305".U
  val MEPC      = "h341".U
  val MCAUSE    = "h342".U
  val MCYCLE    = "hb00".U
  val MCYCLEH   = "hb80".U
  val MVENDORID = "hf11".U
  val MARCHID   = "hf12".U
}
