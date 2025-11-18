package projectn.VGA

import chisel3._

class VGA extends Module {
  val io = IO(new Bundle {
    val vagData = Input(UInt(24.W))
    val hAddr   = Output(UInt(10.W))
    val vAddr   = Output(UInt(10.W))
    val hSync   = Output(Bool())
    val vSync   = Output(Bool())
    val valid   = Output(Bool())
    val vgaR    = Output(UInt(8.W))
    val vgaG    = Output(UInt(8.W))
    val vgaB    = Output(UInt(8.W))
  })

  val hFrontPorch = 96.U
  val hActive     = 144.U
  val hBackPorch  = 784.U
  val hTotal      = 800.U

  val vFrontPorch = 2.U
  val vActive     = 35.U
  val vBackPorch  = 515.U
  val vTotal      = 525.U

  val xCount = RegInit(0.U(10.W))
  val yCount = RegInit(0.U(10.W))
  val hValid = WireDefault(false.B)
  val vValid = WireDefault(false.B)

  when(xCount === hTotal) {
    xCount := 1.U
    when(yCount === vTotal) {
      yCount := 1.U
    }.otherwise {
      yCount := yCount + 1.U
    }
  }.otherwise {
    xCount := xCount + 1.U
  }

  io.hSync := xCount > hFrontPorch
  io.vSync := yCount > vFrontPorch

  hValid   := (xCount > hActive) & (xCount <= hBackPorch)
  vValid   := (yCount > vActive) & (yCount <= vBackPorch)
  io.valid := hValid & vValid

  io.hAddr := Mux(hValid, xCount - 145.U, 0.U)
  io.vAddr := Mux(vValid, yCount - 36.U, 0.U)

  io.vgaR := io.vagData(23, 16)
  io.vgaG := io.vagData(15, 8)
  io.vgaB := io.vagData(7, 0)
}
