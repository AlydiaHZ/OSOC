package npc.core.modules

import chisel3._
import chisel3.util._

class IDUFlags extends Bundle {
  val aluOp  = Output(UInt(10.W)) // funct7 + funct3
  val brType = Output(UInt(3.W))

  val isLoad   = Output(Bool())
  val isStore  = Output(Bool())
  val isBranch = Output(Bool())
  val isJal    = Output(Bool())
  val isJalr   = Output(Bool())
  val isAuipc  = Output(Bool())
  val isLui    = Output(Bool())
  val isOP_IMM = Output(Bool())
  val isOP     = Output(Bool())
  val isSystem = Output(Bool())
}

class IDUOutput extends Bundle {
  val rs1 = Output(UInt(5.W))
  val rs2 = Output(UInt(5.W))
  val rd  = Output(UInt(5.W))
  val imm = Output(UInt(32.W))
}

class IDU extends Module {
  val in    = IO(Flipped(new IFUOutput))
  val out   = IO(new IDUOutput)
  val flags = IO(new IDUFlags)

  private val io   = out
  private val inst = in.rdata

  val opcode      = inst(6, 0)
  val majorOpcode = inst(6, 2)
  val rd          = inst(11, 7)
  val funct3      = inst(14, 12)
  val rs1         = inst(19, 15)
  val rs2         = inst(24, 20)
  val funct7      = inst(31, 25)

  io.rs1 := rs1
  io.rs2 := rs2
  io.rd  := rd

  val immI = Cat(Fill(20, inst(31)), inst(31, 20))
  val immS = Cat(Fill(20, inst(31)), inst(31, 25), inst(11, 7))
  val immB = Cat(Fill(19, inst(31)), inst(31), inst(7), inst(30, 25), inst(11, 8), 0.U(1.W))
  val immU = Cat(inst(31, 12), Fill(12, 0.U))
  val immJ = Cat(Fill(11, inst(31)), inst(31), inst(19, 12), inst(20), inst(30, 21), 0.U(1.W))

  flags.isLoad   := (majorOpcode === "b00000".U)
  flags.isStore  := (majorOpcode === "b01000".U)
  flags.isBranch := (majorOpcode === "b11000".U)
  flags.isJalr   := (majorOpcode === "b11001".U)
  flags.isJal    := (majorOpcode === "b11011".U)
  flags.isOP_IMM := (majorOpcode === "b00100".U)
  flags.isOP     := (majorOpcode === "b01100".U)
  flags.isSystem := (majorOpcode === "b11100".U)
  flags.isAuipc  := (majorOpcode === "b00101".U)
  flags.isLui    := (majorOpcode === "b01101".U)

  val imm = WireDefault(0.U(32.W))
  printf(p"0x${Hexadecimal(inst)}\t")
  when(flags.isLoad || flags.isOP_IMM || flags.isJalr) {
    imm := immI
    printf(p"I")
  }.elsewhen(flags.isStore) {
    imm := immS
    printf(p"S")
  }.elsewhen(flags.isBranch) {
    imm := immB
    printf(p"B")
  }.elsewhen(flags.isJal) {
    imm := immJ
    printf(p"J")
  }.elsewhen(flags.isAuipc || flags.isLui) {
    imm := immU
    printf(p"U")
  }.otherwise {
    printf(p"R")
  }
  printf(p"\t${imm.asSInt}\n")

  io.imm := imm

  flags.aluOp := Cat(funct7, funct3)

  flags.brType := funct3
}
