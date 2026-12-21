
`timescale 1ns / 1ps

module subtractor(
    input wire [1:0] A, B,
    output wire [2:0] S
);

    S2_gate U2 (
        .a(A[1]),
        .b(A[0]),
        .c(B[1]),
        .d(B[0]),
        .S2(S[2])
    );

    S1_gate2 U1 (
        .a(A[1]),
        .b(A[0]),
        .c(B[1]),
        .d(B[0]),
        .S1(S[1])
    );

    xor_gate U0 (
        .b(A[0]),
        .d(B[0]),
        .S0(S[0])
    );

endmodule
