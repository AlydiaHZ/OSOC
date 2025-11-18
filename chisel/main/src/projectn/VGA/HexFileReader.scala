package projectn.VGA

import chisel3._
import chisel3.util._
import chisel3.util.experimental.loadMemoryFromFile

class HexFileReader(dataWidth: Int = 24, depth: Int = 524287, hexFile: String = "resource/picture.hex") extends Module {
  val io = IO(new Bundle {
    val hAddr   = Input(UInt(10.W))
    val vAddr   = Input(UInt(9.W))
    val dataOut = UInt(dataWidth.W)
  })

  val memory = Mem(depth, UInt(dataWidth.W))

  if (hexFile.nonEmpty) {
    loadMemoryFromFile(memory, hexFile)
  }

  io.dataOut := memory(Cat(io.hAddr, io.vAddr))
}
