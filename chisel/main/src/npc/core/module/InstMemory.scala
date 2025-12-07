package npc.core.module

import chisel3._
import chisel3.util._

class InstMemoryIO extends Bundle {
  val raddr = Input(UInt(32.W))
  val rdata = Output(UInt(32.W))
}

class InstMemory extends BlackBox with HasBlackBoxInline {
  val io = IO(new InstMemoryIO)

  setInline(
    "InstMemory.sv",
    """|module InstMemory(
       |  input  [31:0] raddr,
       |  output [31:0] rdata
       |);
       |  import "DPI-C" function int unsigned paddr_fetch_dpi (input int unsigned addr, input int len);
       |  assign rdata = paddr_fetch_dpi(raddr, 4);
       |endmodule
       |""".stripMargin
  )
}
