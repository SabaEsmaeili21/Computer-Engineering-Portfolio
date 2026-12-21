
module alu_beh (
    input  logic signed [15:0] inM, inN,
    input  logic inC,
    input  logic [2:0] opc,

    output logic signed [15:0] outW,
    // signed tells the compiler to interpret a binary number as a signed two's complement number,
    // rather than an unsigned number.
    // This means both inputs are 16-bit numbers that can represent positive and negative values.
    output logic zer, neg, grt, ovf
);

    logic signed [17:0] M, N, result;
    // Although the output is 16 bits, we need more bits internally to detect overflow.

    // Approximate signed division by 5
    function automatic logic signed [17:0] div5(
        input logic signed [15:0] x
    );
        logic [15:0] mag, q;
        // mag: magnitude (absolute value) of the input.
        // q: temporary variable used to calculate the quotient.
        // They are unsigned because we perform the division on positive magnitudes and restore the sign afterward.
        begin
            mag = x[15] ? (~x + 16'd1) : x;
            // Since x[15] is the sign bit
            // if it's negative, invert all bits and then add one

            // shifting an unsigned number to the right by k bits is equivalent to integer division by (2^k.
            q = (mag >> 1) + (mag >> 2);
            q = q + (q >> 4);
            q = q + (q >> 8);
            q = q >> 2;

            div5 = x[15] ? (~{2'b00, q} + 18'd1)
            :   {2'b00, q};
            // {2'b00, q} Concatenates two zero bits with the 16-bit quotient to produce an 18-bit number.
            // $signed(...) Tells SystemVerilog to interpret that number as signed.
        end
    endfunction

    always @(inM or inN or inC or opc) begin

        // Sign extension
        M = {{2{inM[15]}}, inM};
        N = {{2{inN[15]}}, inN};
        // inM[15] Bit selection
        // {2{inM[15]}} replication
        // {{2{inM[15]}}, inM} Concatenation
        // Joins the two replicated sign bits with the original 16-bit number, creating an 18-bit number.

        result = 0;
        outW = 0;
        ovf = 0;

        case (opc)
            3'b000: result = M + N +
                             $signed({17'b0, inC});

            3'b001: result = M + div5(inN);

            3'b010: result = M + 18'sd1;

            3'b011: result = M * 18'sd3;

            3'b100: outW = inM & inN;

            3'b101: outW = inM | inN;

            3'b110: outW = ~inM;

            3'b111: outW = inM;

            default: begin
                result = 18'sd0;
                outW = 16'sd0;
                ovf = 1'b0;
            end
        endcase

        // Overflow and saturation
        if (opc[2] == 1'b0) begin // check whether the operation is arithmic
            if (result > 18'sd32767) begin
                // 's -> Signed
                // d -> Decimal
                outW = 16'h7FFF; // hex
                ovf = 1;
            end
            else if (result < -18'sd32768) begin
                outW = 16'h8000;
                ovf = 1;
            end
            else begin
                outW = result[15:0];
                // Since result is 18 bits and outW is 16 bits, we take only the lower 16 bits.
            end
        end

        // Flags
        zer = (outW == 16'b0);
        neg = outW[15];
        grt = (inM > inN);

    end

endmodule
