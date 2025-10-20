module example();
endmodule
module top(
  input a,
  input b,
  output f
);
  assign f = a ^ b;

  initial begin
    if ($test$plusargs("trace") != 0) begin
       $display("[%0t] Tracing to build/logs/vlt_dump.fst...\n", $time);
       $dumpfile("build/logs/vlt_dump.fst");
       $dumpvars();
    end
    $display("[%0t] Model running...\n", $time);
 end
endmodule
