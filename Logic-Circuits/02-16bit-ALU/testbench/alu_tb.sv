`timescale 1ns/1ps

// preprocessor directives
`ifndef DUT
// ifndef stands for if not defined.
// It checks whether a macro named DUT has already been defined.
    `define DUT alu_hw
`endif

module alu_tb;

    logic signed [15:0] inM, inN;
    logic inC;
    logic [2:0] opc;

    wire signed [15:0] outW;
    wire zer, neg, grt, ovf;

    integer seed = 12345;
    integer tests = 0;
    integer errors = 0;
    integer i;

    logic signed [15:0] randM, randN;
    logic randC;
    logic [2:0] randOpc;

    `DUT dut (
        .inM(inM),
        .inN(inN),
        .inC(inC),
        .opc(opc),
        .outW(outW),
        .zer(zer),
        .neg(neg),
        .grt(grt),
        .ovf(ovf)
    );

    task automatic check(
        input logic signed [15:0] m,
        input logic signed [15:0] n,
        input logic c,
        input logic [2:0] op
    );

        integer raw, q;

        logic signed [15:0] expW;
        logic expOvf, expZer, expNeg, expGrt;

        begin

            inM = m;
            inN = n;
            inC = c;
            opc = op;

            // Reference calculation
            q = n;
            if (q < 0)
                q = -q;

            q = (q / 2) + (q / 4);
            q = q + (q / 16);
            q = q + (q / 256);
            q = q / 4;

            if (n < 0)
                q = -q;

            case (op)
                3'b000: raw = int'(m) + int'(n)
                                       + int'(c);
                3'b001: raw = int'(m) + q;
                3'b010: raw = int'(m) + 1;
                3'b011: raw = int'(m) * 3;
                3'b100: raw = m & n;
                3'b101: raw = m | n;
                3'b110: raw = ~m;
                3'b111: raw = m;
                default: begin
                    $fatal(1, "Invalid opcode: %b", op);
                end
                // int'(...) is a type cast in SystemVerilog
                // Each operand is converted to a 32-bit signed integer before addition.
                // You want to calculate the correct mathematical result independently of the ALU's limited 16-bit output.
            endcase

            expOvf = 0;

            if (!op[2] && raw > 32767) begin
                expW = 32767;
                expOvf = 1;
            end
            else if (!op[2] && raw < -32768) begin
                expW = -32768;
                expOvf = 1;
            end
            else
                expW = raw;

            expZer = (expW == 0);
            expNeg = expW[15];
            expGrt = (m > n);

            #2000;

            tests = tests + 1;

            if ({outW, zer, neg, grt, ovf} !==
                {expW, expZer, expNeg,
                 expGrt, expOvf}) begin

                errors = errors + 1;

                $display(
                    "ERROR: M=%d N=%d C=%b OPC=%b",
                    m, n, c, op
                );

                $display(
                    "Expected=%d Actual=%d",
                    expW, outW
                );
            end
        end
    endtask

    initial begin


        // Test increment with different external carries
        check(10, 20, 0, 3'b010);
        check(10, 20, 1, 3'b010);

        // Test increment with negative M
        check(-1, 20, 0, 3'b010);

        // Test increment with overflow
        check(32767, 20, 1, 3'b010);

        // Test all eight operations
        for (i = 0; i < 8; i = i + 1)
            check(16'sd6, 16'sd3, 1'b0, i[2:0]);

        // Special cases
        check(32767, 1, 0, 3'b000);
        check(-32768, -1, 0, 3'b000);
        check(32767, 0, 1, 3'b000);
        check(-10, 10, 0, 3'b000);
        check(10, 16, 0, 3'b001);
        check(10, -16, 0, 3'b001);
        check(32767, 0, 0, 3'b010);
        check(20000, 0, 0, 3'b011);
        check(-20000, 0, 0, 3'b011);
        check(-32768, 32767, 0, 3'b111);

        // Random testing
        repeat (10000) begin

            randM   = $random(seed);
            randN   = $random(seed);
            randC   = $random(seed);
            randOpc = $random(seed);

            check(randM, randN, randC, randOpc);

        end

        $display("Total tests: %d", tests);
        $display("Total errors: %d", errors);

        if (errors == 0)
            $display("ALL TESTS PASSED");
        else
            $fatal(1, "TEST FAILED"); // terminates the simulation

        $finish;

    end

endmodule
