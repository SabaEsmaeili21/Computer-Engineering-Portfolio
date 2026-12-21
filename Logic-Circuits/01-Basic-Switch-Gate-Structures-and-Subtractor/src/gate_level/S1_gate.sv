// using our xor

`timescale 1ns / 1ps

module S1_gate2 (
    input wire a, b, c, d,
    output wire S1
);

    wire nb, nand_out, and_out, xor_out;

    // ~b & d
    not  #(8,9)  G1 (nb, b);
    nand #(14,10) G2 (nand_out, nb, d);
    not  #(8,9)  G3 (and_out, nand_out);

    // x = a XOR c
    xor_gate X1 (
        .b(a),
        .d(c),
        .S0(xor_out)
    );

    // S1 = x XOR borrow
    xor_gate X2 (
        .b(xor_out),
        .d(and_out),
        .S0(S1)
    );

endmodule
