package npc.core.modules

import chisel3._
import chisel3.util._
import npc.core.regfile._

class EXU extends Module {
  val flags = IO(Flipped(new IDUFlags))
  val in    = IO(Flipped(new RegisterFileOutput))
  val pc    = IO(Input(UInt(32.W)))
  val imm   = IO(Input(UInt(32.W)))
  val out   = IO(new Bundle {
    val aluOut   = Output(UInt(32.W)) // 寄存器数据
    val pcSel    = Output(Bool())
    val pcTarget = Output(UInt(32.W))

    val memAddr  = Output(UInt(32.W))
    val memData  = Output(UInt(32.W))
    val memWrite = Output(Bool())
  })

  val funct7 = flags.aluOp(9, 3)
  val funct3 = flags.aluOp(2, 0)
  val src1R  = in.src1R
  val src2R  = in.src2R
  val src1Rs = in.src1R.asSInt
  val src2Rs = in.src2R.asSInt

  // 操作数选择
  // 对于 AUIPC: opA = pc, opB = imm
  // 对于 OP_IMM / LOAD / JALR: opB = imm
  val opA = Wire(UInt(32.W))
  val opB = Wire(UInt(32.W))

  opA := Mux(flags.isAuipc, pc, src1R)
  opB := Mux(flags.isOP_IMM || flags.isLoad || flags.isJalr, imm.asSInt, src2R)

  val opA_s = opA.asSInt
  val opB_s = opA.asSInt
  val shamt = opB(4, 0)

  val aluRes = WireDefault(0.U(32.U))

  // ALU
  when(flags.isLui) {
    aluRes := imm // lui
  }.elsewhen(flags.isAuipc) {
    aluRes := pc + imm // auipc
  }.elsewhen(flags.isOP || flags.isOP_IMM) {
    switch(funct3) {
      is("b000".U) {
        when(funct7 === "b0100000".U) {
          aluRes := (opA_s - opB_s).asUInt // sub
        }.elsewhen(funct7 === "b0000000".U) {
          aluRes := (opA_s + opB_s).asUInt // add | addi
        }
      }
      is("b001".U) {
        aluRes := (opA << opB(4, 0)) // sll / slli
      }
      is("b010".U) {
        aluRes := (opA_s < opB_s).asUInt // slt / slti
      }
      is("b011".U) {
        aluRes := (opA < opB).asUInt // sltu / sltiu
      }
      is("b100".U) {
        aluRes := opA ^ opB // xor / xori
      }
      is("b101".U) {
        when(funct7 === "b0000000".U) {
          aluRes := (opA >> shamt) // srl | srli
        }.elsewhen(funct7 === "b0100000".U) {
          aluRes := (opA_s >> shamt).asUInt // sra | srai
        }
      }
      is("b110".U) {
        aluRes := opA | opB // or / ori
      }
      is("b111".U) {
        aluRes := opA & opB // and / andi
      }
    }
  }.otherwise {
    aluRes := 0.U
  }

  // 分支
  val brTaken = WireDefault(false.B)

  switch(flags.brType) {
    is("b000".U) {
      brTaken := src1R === src2R // beq
    }
    is("b001".U) {
      brTaken := src1R === src2R // bne
    }
    is("b100".U) {
      brTaken := src1Rs < src2Rs // blt
    }
    is("b101".U) {
      brTaken := src1Rs >= src2Rs // bge
    }
    is("b110".U) {
      brTaken := src1R < src2R // bltu
    }
    is("b111".U) {
      brTaken := src1R >= src2R // bgeu
    }
  }

  val brTarget = Wire(UInt(32.W))
  when(flags.isJal) {
    brTarget := pc + imm // jal
  }.elsewhen(flags.isJalr) {
    brTarget := ((src1R + imm) & (~1.U(1.W)).asUInt) // jalr
  }.otherwise {
    brTarget := pc + imm // BRANCH
  }

  // 内存
  val memAddr  = src1R + imm.asSInt
  val memWdata = src2R

  // 写存
  when(flags.isStore) {
    switch(funct3) {
      is("b000".U) {}
      is("b001".U) {}
      is("b010".U) {}
    }
  }
}
