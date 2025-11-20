package npc.io

import chisel3._
import chisel3.util._

class DataMemory extends BlackBox with HasBlackBoxInline {
  val io = IO(new Bundle {
    val clock = Input(Clock())
    val reset = Input(Bool())
    val raddr = Input(UInt(32.W))
    val ren   = Input(Bool())
    val rlen  = Input(UInt(2.W))
    val rdata = Output(UInt(32.W))
    val waddr = Input(UInt(32.W))
    val wen   = Input(Bool())
    val wlen  = Input(UInt(2.W))
    val wdata = Input(UInt(32.W))
  })

  setInline(
    "DataMemory.sv",
    """|module DataMemory(
       |  input         clock,
       |  input         reset,
       |  input  [31:0] raddr,
       |  input         ren,
       |  input  [1:0]  rlen,
       |  output [31:0] rdata,
       |  input  [31:0] waddr,
       |  input         wen,
       |  input  [1:0]  wlen,
       |  input  [31:0] wdata
       |);
       |  import "DPI-C" function int unsigned paddr_read_dpi (input int unsigned addr, input int len);
       |  import "DPI-C" function void paddr_write_dpi(input int unsigned addr, input int len, input int unsigned data);
       |
       |  assign rdata = ren ? paddr_read_dpi(raddr, 1 << rlen) : 32'd0;
       |
       |  always @(posedge clock) begin
       |    if (wen)
       |      paddr_write_dpi(waddr, 1 << wlen, wdata);
       |  end
       |endmodule
       |""".stripMargin
  )
}
