package projectn.VGA

import chisel3._

class top extends Module {
  val io = IO(new Bundle {
    val hSync = Output(Bool())
    val vSync = Output(Bool())
    val valid = Output(Bool())
    val vgaR  = Output(UInt(8.W))
    val vgaG  = Output(UInt(8.W))
    val vgaB  = Output(UInt(8.W))
  })

  val vga     = Module(new VGA)
  val hex     = Module(new HexFileReader)
  val hAddr   = Wire(UInt(10.W))
  val vAddr   = Wire(UInt(10.W))
  val vgaData = Wire(UInt(24.W))

  io.hSync := vga.io.hSync
  io.vSync := vga.io.vSync
  io.valid := vga.io.valid
  io.vgaR  := vga.io.vgaR
  io.vgaG  := vga.io.vgaG
  io.vgaB  := vga.io.vgaB

  hAddr   := vga.io.hAddr
  vAddr   := vga.io.vAddr
  vgaData := hex.io.dataOut

  hex.io.hAddr   := hAddr
  hex.io.vAddr   := vAddr(8, 0)
  vga.io.vagData := vgaData
}
