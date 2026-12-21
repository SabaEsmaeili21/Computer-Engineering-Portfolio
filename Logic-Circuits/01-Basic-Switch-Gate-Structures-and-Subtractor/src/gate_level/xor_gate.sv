`timescale 1ns/1ps
module xor_gate(input wire b, d, output wire S0);

    wire nand_out;
    wire and_out;
    wire nor_out;

    nand #(14, 10) G1 (nand_out, b, d);
    not #(8, 9) G2 (and_out, nand_out);
    nor #(16, 18) G3 (nor_out, b, d);
    nor #(16, 18) G4 (S0, and_out, nor_out);

endmodule
