`timescale 1ns/10ps
module tb_delay;
  reg [31:0] m = 32'd300;
  initial begin
    $display("start t=%0t", $time);
    #((m + 300) * 32'd1_000_000);
    $display("after_expr t=%0t", $time);
    #1_000_000;
    $display("after_1ms t=%0t", $time);
    $finish;
  end
endmodule
