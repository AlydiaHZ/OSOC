package projectn.simpleALU

import chisel3._
import chisel3.util.MuxLookup

class simpleALU(WIDTH: Int) extends Module {
  val io = IO(new Bundle {
    val A        = Input(SInt(WIDTH.W))
    val B        = Input(SInt(WIDTH.W))
    val sel      = Input(UInt(3.W))
    val result   = Output(SInt(WIDTH.W))
    val zero     = Output(Bool())
    val carry    = Output(Bool()) // 无符号的 carry/borrow 标志
    val overflow = Output(Bool()) // 有符号的溢出标志
  })

  val addResS = Wire(SInt((WIDTH + 1).W))
  val subResS = Wire(SInt((WIDTH + 1).W))
  addResS := io.A +& io.B
  subResS := io.A -& io.B

  val out = Wire(SInt(WIDTH.W))
  out := MuxLookup(io.sel, 0.S)(
    Seq(
      "b000".U -> addResS(WIDTH - 1, 0).asSInt, // ADD
      "b001".U -> subResS(WIDTH - 1, 0).asSInt, // SUB
      "b010".U -> (~io.A).asSInt,               // NOT
      "b011".U -> (io.A & io.B).asSInt,         // AND
      "b100".U -> (io.A | io.B).asSInt,         // OR
      "b101".U -> (io.A ^ io.B).asSInt,         // XOR
      "b110".U -> Mux(io.A < io.B, 1.S, 0.S),   // SLT
      "b111".U -> Mux(io.A === io.B, 1.S, 0.S)  // EQ
    )
  )

  val aU      = io.A.asUInt
  val bU      = io.B.asUInt
  val addResU = Wire(UInt((WIDTH + 1).W))
  val subResU = Wire(UInt((WIDTH + 1).W))
  addResU := aU +& bU
  subResU := aU -& bU

  val addCarry = addResU(WIDTH) // 无符号加法的进位位
  val subCarry = subResU(WIDTH) // 无符号减法的借/进位位（根据习惯，此位为 borrow 指示）

  val aSign = io.A(WIDTH - 1)
  val bSign = io.B(WIDTH - 1)
  val rSign = out(WIDTH - 1)

  val addOverflow = (aSign === bSign) && (rSign =/= aSign)
  val subOverflow = (aSign =/= bSign) && (rSign =/= aSign)

  io.result   := out
  io.zero     := (out === 0.S)
  io.carry    := Mux(io.sel === "b000".U, addCarry, Mux(io.sel === "b001".U, subCarry, false.B))
  io.overflow := Mux(io.sel === "b000".U, addOverflow, Mux(io.sel === "b001".U, subOverflow, false.B))
}
