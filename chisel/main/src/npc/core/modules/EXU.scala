package npc.core.modules

import chisel3._
import chisel3.util._
import npc.core.regfile._

class EXUInput extends Bundle {
  val flags = Flipped(new IDUFlags)
  val reg   = Flipped(new RegisterFileOutput)
  val pc    = Input(UInt(32.W))
  val imm   = Input(UInt(32.W))
}

class EXUMemOutput extends Bundle {
  val memAddr  = Output(UInt(32.W))
  val memData  = Output(UInt(32.W))
  val memLen   = Output(UInt(2.W))
  val memSign  = Output(Bool())
  val memWrite = Output(Bool()) // 1: 访问内存, 0: 访问寄存器
  val memRead  = Output(Bool())
}

class EXUOutput extends Bundle {
  val aluOut   = Output(UInt(32.W)) // 寄存器数据
  val pcSel    = Output(Bool())     // 1: 跳转执行, 0: 顺序执行
  val pcTarget = Output(UInt(32.W)) // 动态 pc

  val mem = new EXUMemOutput
}

class EXU extends Module {
  val in  = IO(new EXUInput)
  val out = IO(new EXUOutput)

  val flags  = in.flags
  val imm    = in.imm
  val funct7 = flags.aluOp(9, 3)
  val funct3 = flags.aluOp(2, 0)
  val src1R  = in.reg.src1R
  val src2R  = in.reg.src2R

  // 操作数选择
  // 对于 AUIPC: opA = pc, opB = imm
  // 对于 OP_IMM / LOAD / JALR: opB = imm
  val opA = Wire(UInt(32.W))
  val opB = Wire(UInt(32.W))

  opA := Mux(flags.isAuipc, in.pc, src1R)
  opB := Mux(flags.isOP_IMM || flags.isLoad || flags.isJalr, imm, src2R)

  val opA_s = opA.asSInt
  val opB_s = opB.asSInt
  val shamt = opB(4, 0)

  val aluRes = WireDefault(0.U(32.W))

  // ALU
  when(flags.isLui) {
    aluRes := in.imm; printf(p"lui $imm") // lui
  }.elsewhen(flags.isAuipc) {
    aluRes := in.pc + imm; printf(p"auipc 0x${Hexadecimal(in.pc)} $imm") // auipc
  }.elsewhen(flags.isOP || flags.isOP_IMM) {
    switch(funct3) {
      is("b000".U) {
        when(funct7 === "b0100000".U) {
          aluRes := (opA_s - opB_s).asUInt; printf(p"sub $opA_s - $opB_s") // sub
        }.elsewhen(funct7 === "b0000000".U) {
          aluRes := (opA_s + opB_s).asUInt; printf(p"add $opA_s + $opB_s") // add | addi
        }
      }
      is("b001".U) { aluRes := (opA << opB(4, 0)); printf(p"sll $opA << ${opB(4, 0)}") } // sll | slli
      is("b010".U) { aluRes := (opA_s < opB_s).asUInt; printf(p"slt $opA < ${opB(4, 0).asUInt}") } // slt | slti
      is("b011".U) { aluRes := (opA < opB).asUInt; printf(p"sltu $opA < $opB") } // sltu | sltiu
      is("b100".U) { aluRes := opA ^ opB; printf(p"xor $opA ^ $opB") } // xor | xori
      is("b101".U) {
        when(funct7 === "b0000000".U) {
          aluRes := (opA >> shamt); printf(p"srl $opA >> $shamt") // srl | srli
        }.elsewhen(funct7 === "b0100000".U) {
          aluRes := (opA_s >> shamt).asUInt; printf(p"sra $opA_s >> $shamt") // sra | srai
        }
      }
      is("b110".U) { aluRes := opA | opB; printf(p"or $opA | $opB") } // or | ori
      is("b111".U) { aluRes := opA & opB; printf(p"and $opA & $opB") } // and | andi

    }
  }.otherwise {
    aluRes := 0.U
  }

  // 分支
  val brTaken = WireDefault(false.B)

  when(flags.isBranch) {
    switch(flags.brType) {
      is("b000".U) { brTaken := opA === opB; printf(p"beq $opA $opB") } // beq
      is("b001".U) { brTaken := opA =/= opB; printf(p"bne $opA $opB") } // bne
      is("b100".U) { brTaken := opA_s < opB_s; printf(p"blt $opA $opB") } // blt
      is("b101".U) { brTaken := opA_s >= opB_s; printf(p"bge $opA $opB") } // bge
      is("b110".U) { brTaken := opA < opB; printf(p"bltu $opA $opB") } // bltu
      is("b111".U) { brTaken := opA >= opB; printf(p"bgeu $opA $opB") } // bgeu
    }
  }

  val brTarget = Wire(UInt(32.W))
  when(flags.isJal) {
    brTarget := in.pc + imm; printf(p"jal ${in.pc} $imm") // jal
  }.elsewhen(flags.isJalr) {
    brTarget := ((src1R + imm) & "hfffffffe".U); printf(p"jalr $src1R $imm") // jalr
  }.otherwise {
    brTarget := in.pc + imm // BRANCH
  }
  printf(p"\n")

  // 内存
  val memLen  = WireDefault(0.U(2.W))
  val memSign = WireDefault(false.B)

  when(flags.isStore) {
    switch(funct3) {
      is("b000".U) { memLen := 0.U } // sb
      is("b001".U) { memLen := 1.U } // sh
      is("b010".U) { memLen := 2.U } // sw
    }
  }

  when(flags.isLoad) {
    switch(funct3) {
      is("b000".U) { memLen := 0.U; memSign := true.B } // lb
      is("b001".U) { memLen := 1.U; memSign := true.B } // lh
      is("b010".U) { memLen := 2.U; memSign := true.B } // lw
      is("b100".U) { memLen := 0.U; memSign := false.B } // lbu
      is("b101".U) { memLen := 1.U; memSign := false.B } // lhu
    }
  }

//  val illegal =
//    flags.isLoad ||
//      flags.isStore ||
//      flags.isBranch ||
//      flags.isJal ||
//      flags.isJalr ||
//      flags.isAuipc ||
//      flags.isLui ||
//      flags.isOP_IMM ||
//      flags.isOP ||
//      flags.isSystem

  // 输出
  out.aluOut   := aluRes
  out.pcSel    := brTaken
  out.pcTarget := brTarget

  out.mem.memAddr  := (src1R.asSInt + imm.asSInt).asUInt
  out.mem.memData  := src2R
  out.mem.memLen   := memLen
  out.mem.memSign  := memSign
  out.mem.memWrite := flags.isStore
  out.mem.memRead  := flags.isLoad
}
