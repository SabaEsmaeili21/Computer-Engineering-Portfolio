`timescale 1ns / 1ps
module tb_subtractor;

    reg [1:0] A, B;
    wire [2:0] S;

    reg [2:0] expected, old_output;

    integer i, j, k;
    integer errors = 0;
    integer to_state;

    real start_time;
    real last_change[3]; // real last_change[0:2]
    real delay_value;

    real max_rise = 0;
    real max_fall = 0;

    integer rise_from = 0, rise_to = 0;
    integer fall_from = 0, fall_to = 0;
    integer rise_bit = 0, fall_bit = 0;

    subtractor dut (
        .A(A),
        .B(B),
        .S(S)
    );

    // Record the last change of each output
    always @(S[0])
        last_change[0] = $realtime;

    always @(S[1])
        last_change[1] = $realtime;

    always @(S[2])
        last_change[2] = $realtime;

    initial begin

        // Part i: Functional verification
        for(i = 0; i < 4; i++) begin
            for(j = 0; j < 4; j++) begin

                A = i;
                B = j;
                #200;

                expected = {1'b0,A} - {1'b0,B};
                // {} means concatenation (joining bits together).
                // - 1'b0 means a 1-bit binary zero
                // - A is a 2-bit variable.
                // - {1'b0, A} joins them into a 3-bit number.
                // we add a zero to the left Because our subtractor produces a 3-bit output,
                // even though A and B are only 2 bits.
                // The third bit allows us to represent negative subtraction results in two's complement.

                $display("A=%b B=%b S=%b Expected=%b",
                         A, B, S, expected);

                if(S !== expected) begin
                    $display("Mismatch!");
                    errors++;
                end
            end
        end

        // Part j: Timing verification (SIC only)
        for(i = 0; i < 16; i++) begin
            for(j = 0; j < 4; j++) begin

                // Initial state
                {A,B} = i;
                #200;

                old_output = S;
                start_time = $realtime;

                // Change exactly one input bit
                to_state = i ^ (1 << j);
                // << means shift left.
                // j Binary result
                // 0 0001
                // 1 0010
                // 2 0100
                // 3 1000
                {A,B} = to_state;
                #200;

                expected = {1'b0,A} - {1'b0,B};

                // Analyze all three output bits
                for(k = 0; k < 3; k++) begin

                    if(S[k] !== old_output[k] &&
                       S[k] === expected[k]) begin

                        delay_value =
                            last_change[k] - start_time;

                        if(S[k] == 1 &&
                           delay_value > max_rise) begin

                            max_rise = delay_value;
                            rise_from = i;
                            rise_to = to_state;
                            rise_bit = k;
                        end

                        if(S[k] == 0 &&
                           delay_value > max_fall) begin

                            max_fall = delay_value;
                            fall_from = i;
                            fall_to = to_state;
                            fall_bit = k;
                        end
                    end
                end
            end
        end

        $display("\n===== RESULTS =====");

        if(errors == 0)
            $display("PASS: Functional verification");
        else
            $display("FAIL: %0d errors", errors);

        $display("Maximum rise delay: %0.3f ns",
                 max_rise);

        $display("S%0d: %04b -> %04b",
                 rise_bit, rise_from[3:0],
                 rise_to[3:0]);

        $display("Maximum fall delay: %0.3f ns",
                 max_fall);

        $display("S%0d: %04b -> %04b",
                 fall_bit, fall_from[3:0],
                 fall_to[3:0]);

        $display("Worst-case delay: %0.3f ns",
                 (max_rise > max_fall) ?
                 max_rise : max_fall);

        $finish;
    end

endmodule
