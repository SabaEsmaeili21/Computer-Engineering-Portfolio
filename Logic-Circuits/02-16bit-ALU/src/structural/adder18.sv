
module adder18 (
    input  wire [17:0] A, B,
    input  wire Cin,
    output wire [17:0] R
);

    wire [18:0] C;
    wire [17:0] P;

    assign C[0] = Cin;

    genvar i;

    generate // a generate block is used to create multiple copies of hardware components without
    // writing the same code repeatedly.
        for (i = 0; i < 18; i = i + 1)
        begin : g_FA

            assign P[i] = A[i] ^ B[i];
            assign R[i] = P[i] ^ C[i];
            assign C[i+1] = (A[i] & B[i]) |
                            (P[i] & C[i]);

        end
    endgenerate

endmodule
