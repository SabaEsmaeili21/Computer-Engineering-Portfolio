
module alu_hw (
    input  wire signed [15:0] inM, inN,
    input  wire inC,
    input  wire [2:0] opc,

    output wire signed [15:0] outW,
    output wire zer, neg, grt, ovf
);

    wire signed [17:0] M, N;
    wire signed [17:0] B, Q, R;

    wire Cin;

    wire [15:0] arithmetic_result;
    wire [15:0] logic_result;

    // Sign extension
    assign M = {{2{inM[15]}}, inM};
    assign N = {{2{inN[15]}}, inN};


    // Approximate division by 5
    div5_hw divider (
        .N(inN),
        .Q(Q)
    );


    // 18-bit 4-to-1 operand MUX
    assign B =
        (opc[1:0] == 2'b00) ? N :
        (opc[1:0] == 2'b01) ? Q :
        (opc[1:0] == 2'b10) ? 18'd0 :
                             (M << 1);


    // Carry input control
    assign Cin = (~opc[2]) & (~opc[0]) &
                 (opc[1] | inC);


    // Shared 18-bit adder
    adder18 shared_adder (
        .A(M),
        .B(B),
        .Cin(Cin),
        .R(R)
    );


    // Overflow detection
    assign ovf = (~opc[2]) &
                 ((R[17] ^ R[15]) |
                  (R[16] ^ R[15]));


    // Saturation
    assign arithmetic_result =
        ovf ? (R[17] ? 16'h8000 : 16'h7FFF)
            : R[15:0];


    // 16-bit logical unit and 4-to-1 MUX
    assign logic_result =
        (opc[1:0] == 2'b00) ? (inM & inN) :
        (opc[1:0] == 2'b01) ? (inM | inN) :
        (opc[1:0] == 2'b10) ? (~inM) :
                             inM;


    // Final 16-bit 2-to-1 MUX
    assign outW = opc[2] ? logic_result
                         : arithmetic_result;


    // Flags
    assign zer = ~(|outW);
    assign neg = outW[15];
    assign grt = (inM > inN);

endmodule
