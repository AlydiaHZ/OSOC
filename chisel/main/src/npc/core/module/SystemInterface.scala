package npc.core.module

import chisel3._
import chisel3.util._

class SystemInterface extends BlackBox with HasBlackBoxInline {
  val io = IO(new Bundle {
    val in = Input(Bool())
  })

  setInline(
    "SystemInterface.sv",
    """|module SystemInterface(
       |  input  logic in
       |);
       |  import "DPI-C" function void ebreak();
       |
       |  always_comb begin
       |    if (in) begin
       |      ebreak();
       |    end
       |  end
       |endmodule
       |""".stripMargin
  )
}
