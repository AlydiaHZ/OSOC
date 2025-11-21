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
  val illegal  = Output(Bool())     // 合法指令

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
  val opA_s  = opA.asSInt
  val opB_s  = opB.asSInt
  val shamt  = opB(4, 0)
  val aluRes = WireDefault(0.U(32.W))

  // ALU
  when(flags.isLui) {
    aluRes := in.imm; printf(p"lui") // lui
  }.elsewhen(flags.isAuipc) {
    aluRes := in.pc + imm; printf(p"auipc") // auipc
  }.elsewhen(flags.isOP || flags.isOP_IMM) {
    switch(funct3) {
      is("b000".U) {
        when(funct7 === "b0100000".U) {
          aluRes := (opA_s - opB_s).asUInt; printf(p"sub") // sub
        }.elsewhen(funct7 === "b0000000".U) {
          aluRes := (opA_s + opB_s).asUInt; printf(p"add") // add | addi
        }
      }
      is("b001".U) { aluRes := (opA << opB(4, 0)); printf(p"sll") } // sll | slli
      is("b010".U) { aluRes := (opA_s < opB_s).asUInt; printf(p"slt") } // slt | slti
      is("b011".U) { aluRes := (opA < opB).asUInt; printf(p"sltu") } // sltu | sltiu
      is("b100".U) { aluRes := opA ^ opB; printf(p"xor") } // xor | xori
      is("b101".U) {
        when(funct7 === "b0000000".U) {
          aluRes := (opA >> shamt); printf(p"srl") // srl | srli
        }.elsewhen(funct7 === "b0100000".U) {
          aluRes := (opA_s >> shamt).asUInt; printf(p"sra") // sra | srai
        }
      }
      is("b110".U) { aluRes := opA | opB; printf(p"or") } // or | ori
      is("b111".U) { aluRes := opA & opB; printf(p"and") } // and | andi
    }
  }.otherwise {
    aluRes := 0.U
  }

  // 分支
  val brTaken = WireDefault(false.B)
  when(flags.isBranch) {
    switch(flags.brType) {
      is("b000".U) { brTaken := opA === opB; printf(p"beq") } // beq
      is("b001".U) { brTaken := opA =/= opB; printf(p"bne") } // bne
      is("b100".U) { brTaken := opA_s < opB_s; printf(p"blt") } // blt
      is("b101".U) { brTaken := opA_s >= opB_s; printf(p"bge") } // bge
      is("b110".U) { brTaken := opA < opB; printf(p"bltu") } // bltu
      is("b111".U) { brTaken := opA >= opB; printf(p"bgeu") } // bgeu
    }
  }

  // 跳转
  val brTarget = Wire(UInt(32.W))
  when(flags.isJal) {
    brTaken  := true.B
    brTarget := in.pc + imm; printf(p"jal") // jal
  }.elsewhen(flags.isJalr) {
    brTaken  := true.B
    brTarget := ((src1R + imm) & "hfffffffe".U); printf(p"jalr") // jalr
  }.otherwise {
    brTarget := in.pc + imm // BRANCH
  }

  // 内存
  val memLen  = WireDefault(0.U(2.W))
  val memSign = WireDefault(false.B)
  when(flags.isStore) {
    switch(funct3) {
      is("b000".U) { memLen := 0.U; printf(p"sb") } // sb
      is("b001".U) { memLen := 1.U; printf(p"sh") } // sh
      is("b010".U) { memLen := 2.U; printf(p"sw") } // sw
    }
  }
  when(flags.isLoad) {
    switch(funct3) {
      is("b000".U) { memLen := 0.U; memSign := true.B; printf(p"lb") } // lb
      is("b001".U) { memLen := 1.U; memSign := true.B; printf(p"lh") } // lh
      is("b010".U) { memLen := 2.U; memSign := true.B; printf(p"lw") } // lw
      is("b100".U) { memLen := 0.U; memSign := false.B; printf(p"lbu") } // lbu
      is("b101".U) { memLen := 1.U; memSign := false.B; printf(p"lhu") } // lhu
    }
  }

  printf(p"\n")

  // 输出
  val illegal =
    flags.isLoad ||
      flags.isStore ||
      flags.isBranch ||
      flags.isJal ||
      flags.isJalr ||
      flags.isAuipc ||
      flags.isLui ||
      flags.isOP_IMM ||
      flags.isOP ||
      flags.isSystem

  out.aluOut   := aluRes
  out.pcSel    := brTaken
  out.pcTarget := brTarget
  out.illegal  := illegal

  out.mem.memAddr  := (src1R.asSInt + imm.asSInt).asUInt
  out.mem.memData  := src2R
  out.mem.memLen   := memLen
  out.mem.memSign  := memSign
  out.mem.memWrite := flags.isStore
  out.mem.memRead  := flags.isLoad
}
