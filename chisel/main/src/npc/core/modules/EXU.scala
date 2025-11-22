package npc.core.modules

import chisel3._
import chisel3.util._
import npc.core.regfile._
import npc.utils.Printer
import npc.io.SystemInterface

class EXUInput extends Bundle {
  val flags = Flipped(new IDUFlags)
  val reg   = Flipped(new RegisterFileOutput)
  val pc    = Input(UInt(32.W))
  val imm   = Input(UInt(32.W))
  val inst  = Input(UInt(32.W))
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
  opB := Mux(flags.isOP_IMM || flags.isLoad || flags.isJalr || flags.isAuipc, imm, src2R)
  val opA_s  = opA.asSInt
  val opB_s  = opB.asSInt
  val shamt  = opB(4, 0)
  val aluRes = WireDefault(0.U(32.W))

  // ALU
  Printer(p"0x${Hexadecimal(in.pc)}\t0x${Hexadecimal(in.inst)}\t")
  when(flags.isLui) { aluRes := in.imm; Printer(p"lui") } // lui
  when(flags.isAuipc) { aluRes := in.pc + imm; Printer(p"auipc") } // auipc
  when(flags.isOP) {
    switch(funct3) {
      is("b000".U) {
        switch(funct7) {
          is("b0100000".U) { aluRes := (opA_s - opB_s).asUInt; Printer(p"sub") } // sub
          is("b0000000".U) { aluRes := (opA_s + opB_s).asUInt; Printer(p"add") } // add
          is("b0000001".U) { aluRes := (opA_s * opB_s).asUInt; Printer(p"mul") } // mul
        }
      }
      is("b001".U) {
        switch(funct7) {
          is("b0000000".U) { aluRes := opA << shamt; Printer(p"sll") } // sll
          is("b0000001".U) { aluRes := (opA_s * opB_s).asUInt(63, 32); Printer(p"mulh") } // mulh
        }
      }
      is("b010".U) {
        switch(funct7) {
          is("b0000000".U) { aluRes := (opA_s < opB_s).asUInt; Printer(p"slt") } // slt
          is("b0000001".U) { aluRes := (opA_s * opB).asUInt(63, 32); Printer(p"mulhsu") } // mulhsu
        }
      }
      is("b011".U) {
        switch(funct7) {
          is("b0000000".U) { aluRes := (opA < opB).asUInt; Printer(p"sltu") } // sltu
          is("b0000001".U) { aluRes := (opA * opB).asUInt(63, 32); Printer(p"mulhu") } // mulhu
        }
      }
      is("b100".U) {
        switch(funct7) {
          is("b0000000".U) { aluRes := opA ^ opB; Printer(p"xor") } // xor
          is("b0000001".U) {
            aluRes := Mux(opB === 0.U, (-1).S(32.W).asUInt, (opA_s / opB_s).asUInt); Printer(p"div")
          } // div
        }
      }
      is("b101".U) {
        switch(funct7) {
          is("b0000000".U) { aluRes := (opA >> shamt); Printer(p"srl") } // srl
          is("b0100000".U) { aluRes := (opA_s >> shamt).asUInt; Printer(p"sra") } // sra
          is("b0000001".U) { aluRes := Mux(opB === 0.U, ((-1).S(32.W).asUInt), opA / opB); Printer(p"divu") } // divu
        }
      }
      is("b110".U) {
        switch(funct7) {
          is("b0000000".U) { aluRes := opA | opB; Printer(p"or") } // or
          is("b0000001".U) { aluRes := Mux(opB === 0.U, opA, (opA_s % opB_s).asUInt); Printer(p"rem") } // rem
        }
      }
      is("b111".U) {
        switch(funct7) {
          is("b0000000".U) { aluRes := opA & opB; Printer(p"and") } // and
          is("b0000001".U) { aluRes := Mux(opB === 0.U, opA, (opA % opB)); Printer(p"remu") } // remu
        }
      }
    }
  }

  when(flags.isOP_IMM) {
    switch(funct3) {
      is("b000".U) { aluRes := (opA_s + opB_s).asUInt; Printer(p"addi") } // addi
      is("b001".U) { aluRes := (opA << shamt); Printer(p"slli") } // slli
      is("b010".U) { aluRes := (opA_s < opB_s).asUInt; Printer(p"slti") } // slti
      is("b011".U) { aluRes := (opA < opB).asUInt; Printer(p"sltiu") } // sltiu
      is("b100".U) { aluRes := opA ^ opB; Printer(p"xori") } // xori
      is("b101".U) {
        when(funct7 === "b0000000".U) {
          aluRes := (opA >> shamt); Printer(p"srli") // srli
        }.elsewhen(funct7 === "b0100000".U) {
          aluRes := (opA_s >> shamt).asUInt; Printer(p"srai") // srai
        }
      }
      is("b110".U) { aluRes := opA | opB; Printer(p"ori") } // ori
      is("b111".U) { aluRes := opA & opB; Printer(p"andi") } // andi
    }
  }
  // 分支
  val brTaken = WireDefault(false.B)
  when(flags.isBranch) {
    switch(flags.brType) {
      is("b000".U) { brTaken := opA === opB; Printer(p"beq") } // beq
      is("b001".U) { brTaken := opA =/= opB; Printer(p"bne") } // bne
      is("b100".U) { brTaken := opA_s < opB_s; Printer(p"blt") } // blt
      is("b101".U) { brTaken := opA_s >= opB_s; Printer(p"bge") } // bge
      is("b110".U) { brTaken := opA < opB; Printer(p"bltu") } // bltu
      is("b111".U) { brTaken := opA >= opB; Printer(p"bgeu") } // bgeu
    }
  }

  // 跳转
  val brTarget = Wire(UInt(32.W))
  when(flags.isJal) {
    brTaken  := true.B
    brTarget := in.pc + imm; Printer(p"jal") // jal
    aluRes   := in.pc + 4.U
  }.elsewhen(flags.isJalr) {
    brTaken  := true.B
    brTarget := (src1R + imm) & "hfffffffe".U; Printer(p"jalr") // jalr
    aluRes   := in.pc + 4.U
  }.otherwise {
    brTarget := in.pc + imm // BRANCH
  }

  // 内存
  val memLen  = WireDefault(0.U(2.W))
  val memSign = WireDefault(false.B)
  when(flags.isStore) {
    switch(funct3) {
      is("b000".U) { memLen := 0.U; Printer(p"sb") } // sb
      is("b001".U) { memLen := 1.U; Printer(p"sh") } // sh
      is("b010".U) { memLen := 2.U; Printer(p"sw") } // sw
    }
  }
  when(flags.isLoad) {
    switch(funct3) {
      is("b000".U) { memLen := 0.U; memSign := true.B; Printer(p"lb") } // lb
      is("b001".U) { memLen := 1.U; memSign := true.B; Printer(p"lh") } // lh
      is("b010".U) { memLen := 2.U; memSign := true.B; Printer(p"lw") } // lw
      is("b100".U) { memLen := 0.U; memSign := false.B; Printer(p"lbu") } // lbu
      is("b101".U) { memLen := 1.U; memSign := false.B; Printer(p"lhu") } // lhu
    }
  }

  val system = Module(new SystemInterface)
  system.io.in := false.B
  when(flags.isSystem) {
    when(in.inst === "h00100073".U) { Printer(p"ebreak"); system.io.in := true.B }
  }

  Printer(p"\n")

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
  out.illegal  := !illegal

  out.mem.memAddr  := (src1R.asSInt + imm.asSInt).asUInt
  out.mem.memData  := src2R
  out.mem.memLen   := memLen
  out.mem.memSign  := memSign
  out.mem.memWrite := flags.isStore
  out.mem.memRead  := flags.isLoad
}
