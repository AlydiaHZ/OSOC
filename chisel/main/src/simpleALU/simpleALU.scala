package simpleALU

import chisel3._
import chisel3.util.MuxLookup

class simpleALU(WIDTH: Int) extends Module {
  val io = IO(new Bundle {
    val A        = Input(SInt(WIDTH.W))
    val B        = Input(SInt(WIDTH.W))
    val sel      = Input(UInt(3.W))
    val result   = Output(SInt(WIDTH.W))
    val zero     = Output(Bool())
    val carry    = Output(Bool())
    val overflow = Output(Bool())
  })

  // 扩展到 33 位以便检测进位
  val addRes = Wire(SInt((WIDTH + 1).W))
  val subRes = Wire(SInt((WIDTH + 1).W))

  addRes := io.A.asSInt +& io.B.asSInt
  subRes := io.A.asSInt -& io.B.asSInt

  val addCarry = addRes(WIDTH)
  val subCarry = subRes(WIDTH)

  // 检测溢出
  val addOverflow = (io.A(WIDTH - 1) === io.B(WIDTH - 1)) && (addRes(WIDTH - 1) =/= io.A(WIDTH - 1))
  val subOverflow = (io.A(WIDTH - 1) =/= io.B(WIDTH - 1)) && (subRes(WIDTH - 1) =/= io.A(WIDTH - 1))

  val out = Wire(SInt(WIDTH.W))
  out := MuxLookup(io.sel, 0.S)(
    Seq(
      "b000".U -> addRes(WIDTH - 1, 0).asSInt,
      "b001".U -> subRes(WIDTH - 1, 0).asSInt,
      "b010".U -> (~io.A).asSInt,
      "b011".U -> (io.A & io.B).asSInt,
      "b100".U -> (io.A | io.B).asSInt,
      "b101".U -> (io.A ^ io.B).asSInt,
      "b110".U -> Mux(io.A < io.B, 1.S, 0.S),
      "b111".U -> Mux(io.A === io.B, 1.S, 0.S)
    )
  )

  io.result   := out
  io.zero     := (out === 0.S)
  io.carry    := Mux(io.sel === "b000".U, addCarry, Mux(io.sel === "b001".U, subCarry, false.B))
  io.overflow := Mux(io.sel === "b000".U, addOverflow, Mux(io.sel === "b001".U, subOverflow, false.B))
}
