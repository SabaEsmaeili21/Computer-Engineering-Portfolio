
`timescale 1ns / 1ps

module subtractor_behavioral (
    input wire [1:0] A, B,
    output wire [2:0] S
);

    // Replace 72 with your manual worst-case delay
    assign #75 S = {1'b0, A} - {1'b0, B};

endmodule
