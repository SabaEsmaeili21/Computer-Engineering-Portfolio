
module div5_hw (
    input  wire signed [15:0] N,
    output wire signed [17:0] Q
);

    wire [15:0] mag;
    wire [15:0] q0, q1, q2, q3;

    // Absolute value
    assign mag = N[15] ? (~N + 16'd1) : N;

    // Shift-and-add approximation
    assign q0 = (mag >> 1) + (mag >> 2);

    assign q1 = q0 + (q0 >> 4);

    assign q2 = q1 + (q1 >> 8);

    assign q3 = q2 >> 2;

    // Restore sign
    assign Q = N[15] ? (~{2'b00, q} + 18'd1)
                     :  {2'b00, q};

endmodule
