package npc.core.module

import chisel3._
import chisel3.util._

class DataMemory extends BlackBox with HasBlackBoxInline {
  val io = IO(new Bundle {
    val clock = Input(Clock())
    val reset = Input(Bool())
    val addr  = Input(UInt(32.W))
    val wdata = Input(UInt(32.W))
    val len   = Input(UInt(2.W)) // 0: 1 byte, 1: 2 bytes, 2: 4 bytes
    val ren   = Input(Bool())
    val wen   = Input(Bool())
    val rdata = Output(UInt(32.W))
  })

  setInline(
    "DataMemory.sv",
    """|module DataMemory(
       |  input         clock,
       |  input         reset,
       |  input  [31:0] addr,
       |  input  [31:0] wdata,
       |  input  [1:0]  len,
       |  input         ren,
       |  input         wen,
       |  output [31:0] rdata
       |);
       |  import "DPI-C" function int unsigned paddr_read_dpi (input int unsigned addr, input int len);
       |  import "DPI-C" function void paddr_write_dpi(input int unsigned addr, input int len, input int unsigned data);
       |
       |  assign rdata = ren ? paddr_read_dpi(addr, 1 << len) : 32'd0;
       |
       |  always @(posedge clock) begin
       |    if (wen)
       |      paddr_write_dpi(addr, 1 << len, wdata);
       |  end
       |endmodule
       |""".stripMargin
  )
}
