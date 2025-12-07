package npc.core.module

import chisel3._
import chisel3.util._
import npc.utils.AluOp
import npc.utils.AluOp._

class ALUInput extends Bundle {
  val opA      = Input(UInt(32.W))
  val opB      = Input(UInt(32.W))
  val aluOp    = Input(AluOp())
  val isSigned = Input(Bool())
}

class ALUOutput extends Bundle {
  val aluRes = Output(UInt(32.W))
}
class ALU       extends Module {
  val in  = IO(new ALUInput)
  val out = IO(new ALUOutput)

  val opA_u = in.opA
  val opB_u = in.opB
  val opA_s = in.opA.asSInt
  val opB_s = in.opB.asSInt

  val res = WireDefault(0.U(32.W))
  switch(in.aluOp) {
    is(ADD) { res := Mux(in.isSigned, (opA_s + opB_s).asUInt, opA_u + opB_u) }
    is(SUB) { res := Mux(in.isSigned, (opA_s - opB_s).asUInt, opA_u - opB_u) }
    is(LL) { res := opA_u << opB_u(4, 0) }
    is(RL) { res := Mux(in.isSigned, (opA_s >> opB_u(4, 0)).asUInt, opA_u >> opB_u(4, 0)) }
    is(LT) { res := Mux(in.isSigned, (opA_s < opB_s).asUInt, opA_u < opB_u) }
    is(XOR) { res := opA_u ^ opB_u }
    is(OR) { res := opA_u | opB_u }
    is(AND) { res := opA_u & opB_u }
    is(NONE) { res := 0.U }
  }

  out.aluRes := res
}
