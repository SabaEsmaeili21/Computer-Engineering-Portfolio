module alu_beh (
    input  logic signed [15:0] inM, inN,
    input  logic inC,
    input  logic [2:0] opc,

    output logic signed [15:0] outW,
    output logic zer, neg, grt, ovf
);

    logic signed [17:0] M, N, result;
    function automatic logic signed [17:0] div5(
        input logic signed [15:0] x
    );
        logic [15:0] mag, q;
        begin
            mag = x[15] ? (~x + 16'd1) : x;
            q = (mag >> 1) + (mag >> 2);
            q = q + (q >> 4);
            q = q + (q >> 8);
            q = q >> 2;

            div5 = x[15] ? (~{2'b00, q} + 18'd1)
            :   {2'b00, q};
        end
    endfunction

    always @(inM or inN or inC or opc) begin

        M = {{2{inM[15]}}, inM};
        N = {{2{inN[15]}}, inN};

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

        if (opc[2] == 1'b0) begin
            if (result > 18'sd32767) begin
                outW = 16'h7FFF; // hex
                ovf = 1;
            end
            else if (result < -18'sd32768) begin
                outW = 16'h8000;
                ovf = 1;
            end
            else begin
                outW = result[15:0];
            end
        end
        // Flags
        zer = (outW == 16'b0);
        neg = outW[15];
        grt = (inM > inN);

    end

endmodule
