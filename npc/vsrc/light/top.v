module top(
  input clock,
  input a,
  input b,
  input reset,
  output [15:0] ledr,
  output f
);
  light my_light(
    .clk(clock),
    .rst(reset),
    .led(ledr)
  );

  dual_switch my_switch(
    .a(a),
    .b(b),
    .f(f)
  );

  initial begin
      if ($test$plusargs("trace") != 0) begin
         $dumpfile("build/logs/vlt_dump.fst");
         $dumpvars();
      end
   end
endmodule
