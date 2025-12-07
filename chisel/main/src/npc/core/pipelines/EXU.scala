package npc.core.pipelines

import chisel3._
import chisel3.util._
import npc.core.module.SystemInterface
import npc.core.module._
import npc.utils.AluOp
import npc.utils.AluOp._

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
  val opA = Wire(UInt(32.W))
  val opB = Wire(UInt(32.W))

  opA := MuxCase(src1R, Seq(
    flags.isAuipc  -> in.pc,
    flags.isJalr   -> in.pc,
    flags.isJal    -> in.pc,
    flags.isLui    -> 0.U
  ))

  opB := MuxCase(src2R, Seq(
    flags.isOP_IMM -> imm,
    flags.isLoad   -> imm,
    flags.isAuipc  -> imm,
    flags.isLui    -> imm,
    flags.isJal    -> 4.U,
    flags.isJalr   -> 4.U
  ))

  val opA_s  = opA.asSInt
  val opB_s  = opB.asSInt
  val aluRes = WireDefault(0.U(32.W))

  // ALU
  val aluOp = Wire(AluOp())
  aluOp := NONE
  val aluSigned = WireDefault(false.B)
  val alu       = Module(new ALU())
  alu.in.opA      := opA
  alu.in.opB      := opB
  alu.in.aluOp    := aluOp
  alu.in.isSigned := aluSigned
  aluRes          := alu.out.aluRes

  when(flags.isLui || flags.isAuipc) { aluOp := ADD; } // lui
  when(flags.isOP) {
    switch(funct3) {
      is("b000".U) {
        switch(funct7) {
          is("b0100000".U) { aluOp := SUB; aluSigned := true.B; } // sub
          is("b0000000".U) { aluOp := ADD; aluSigned := true.B; } // add
        }
      }
      is("b001".U) { aluOp := LL; } // sll
      is("b010".U) { aluOp := LT; aluSigned := true.B; } // slt
      is("b011".U) { aluOp := LT; } // sltu
      is("b100".U) { aluOp := XOR; } // xor
      is("b101".U) {
        switch(funct7) {
          is("b0000000".U) { aluOp := RL; } // srl
          is("b0100000".U) { aluOp := RL; aluSigned := true.B; } // sra
        }
      }
      is("b110".U) { aluOp := OR; } // or
      is("b111".U) { aluOp := AND; } // and
    }
  }

  when(flags.isOP_IMM) {
    switch(funct3) {
      is("b000".U) { aluOp := ADD; aluSigned := true.B; } // addi
      is("b001".U) { aluOp := LL; } // slli
      is("b010".U) { aluOp := LT; aluSigned := true.B; } // slti
      is("b011".U) { aluOp := LT; } // sltiu
      is("b100".U) { aluOp := XOR; } // xori
      is("b101".U) {
        when(funct7 === "b0000000".U) {
          aluOp := RL; // srli
        }.elsewhen(funct7 === "b0100000".U) {
          aluOp := RL; aluSigned := true.B; // srai
        }
      }
      is("b110".U) { aluOp := OR; } // ori
      is("b111".U) { aluOp := AND; } // andi
    }
  }
  // 分支
  val brTaken = WireDefault(false.B)
  when(flags.isBranch) {
    switch(flags.brType) {
      is("b000".U) { brTaken := opA === opB; } // beq
      is("b001".U) { brTaken := opA =/= opB; } // bne
      is("b100".U) { brTaken := opA_s < opB_s; } // blt
      is("b101".U) { brTaken := opA_s >= opB_s; } // bge
      is("b110".U) { brTaken := opA < opB; } // bltu
      is("b111".U) { brTaken := opA >= opB; } // bgeu
    }
  }

  // 跳转
  val brTarget = Wire(UInt(32.W))
  when(flags.isJal) {
    brTaken   := true.B
    brTarget  := in.pc + imm // jal
    aluOp     := ADD
  }.elsewhen(flags.isJalr) {
    brTaken   := true.B
    brTarget  := (src1R + imm) & "hfffffffe".U // jalr
    aluOp     := ADD
  }.otherwise {
    brTarget := in.pc + imm // BRANCH
  }

  // 内存
  val memLen  = WireDefault(0.U(2.W))
  val memSign = WireDefault(false.B)
  when(flags.isStore) {
    switch(funct3) {
      is("b000".U) { memLen := 0.U; } // sb
      is("b001".U) { memLen := 1.U; } // sh
      is("b010".U) { memLen := 2.U; } // sw
    }
  }
  when(flags.isLoad) {
    switch(funct3) {
      is("b000".U) { memLen := 0.U; memSign := true.B; } // lb
      is("b001".U) { memLen := 1.U; memSign := true.B; } // lh
      is("b010".U) { memLen := 2.U; memSign := true.B; } // lw
      is("b100".U) { memLen := 0.U; memSign := false.B; } // lbu
      is("b101".U) { memLen := 1.U; memSign := false.B; } // lhu
    }
  }

  val system = Module(new SystemInterface)
  system.io.in := false.B
  when(flags.isSystem) {
    when(in.inst === "h00100073".U) { system.io.in := true.B }
  }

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
