
`timescale 1ns/1ps

module S2_gate (
    input wire a, b, c, d,
    output wire S2
);

    wire na, nb;
    wire nx, x;
    wire np, nq;

    not #(8,9) G1 (na, a);
    not #(8,9) G2 (nb, b);

    nor #(16,18) G3 (nx, na, c);
    not #(8, 9) G4 (x, nx);

    nand #(21, 15) G5 (np, nb, d, x);
    nand #(14, 10) G6 (nq, na, c);
    nand #(14, 10) G7 (S2, np, nq);

endmodule
