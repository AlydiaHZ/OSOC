package projectn.FSM

import chisel3._
import chisel3.util._

class FSM extends Module {
  val io = IO(new Bundle {
    val in  = Input(Bool())
    val rst = Input(Bool())
    val out = Output(UInt(1.W))
  })

  val S0 = 0.U
  val S1 = 1.U
  val S2 = 2.U
  val S3 = 3.U
  val S4 = 4.U
  val S5 = 5.U
  val S6 = 6.U
  val S7 = 7.U
  val S8 = 8.U

  val state     = RegInit(S0)
  val nextState = WireDefault(S0)

  io.out := MuxLookup(state, 0.U)(
    Seq(
      S0 -> 0.U,
      S1 -> 0.U,
      S2 -> 0.U,
      S3 -> 0.U,
      S4 -> 1.U,
      S5 -> 0.U,
      S6 -> 0.U,
      S7 -> 0.U,
      S8 -> 1.U
    )
  )

  nextState := MuxLookup(state, 0.U)(
    Seq(
      S0 -> Mux(io.in, S5, S1),
      S1 -> Mux(io.in, S5, S2),
      S2 -> Mux(io.in, S5, S3),
      S3 -> Mux(io.in, S5, S4),
      S4 -> Mux(io.in, S5, S4),
      S5 -> Mux(io.in, S6, S1),
      S6 -> Mux(io.in, S7, S1),
      S7 -> Mux(io.in, S8, S1),
      S8 -> Mux(io.in, S8, S1)
    )
  )

  when(io.rst) {
    state := S0
  }.otherwise {
    state := nextState
  }
}

