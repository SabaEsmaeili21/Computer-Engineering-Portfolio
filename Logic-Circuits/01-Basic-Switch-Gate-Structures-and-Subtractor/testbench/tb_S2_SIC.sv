`timescale 1ns / 1ps
module tb_S2_SIC;

    reg a, b, c, d;
    wire S2;

    reg expected;

    integer i, j;
    integer error_count = 0;

    integer rise_from = 0, rise_to = 0;
    integer fall_from = 0, fall_to = 0;
    real max_rise = 0, max_fall = 0;
    real delay_value;

    real last_change, start_time;
    reg last_output;

    S2_gate dut(
        .a(a),
        .b(b),
        .c(c),
        .d(d),
        .S2(S2)
    );

    always @(S2)
        last_change = $realtime;

    initial begin

        // Functional verification
        for(i = 0; i < 16; i++) begin
            {a, b, c, d} = i;
            #100;

            expected = (~b & d & (~a | c)) | (~a & c);

            if(S2 !== expected) begin
                $display("Mismatch!");
                error_count++;
            end
        end

        // Timing verification (SIC only)
        for(i = 0; i < 16; i++) begin
            for(j = 0; j < 16; j++) begin

                // Only one input must change
                if ((i ^ j) == 1 ||
                    (i ^ j) == 2 ||
                    (i ^ j) == 4 ||
                    (i ^ j) == 8) begin

                    // Initial combination
                    {a, b, c, d} = i;
                    #100;

                    start_time = $realtime;
                    last_output = S2;

                    // New combination
                    {a, b, c, d} = j;
                    #100;

                    expected = (~b & d & (~a | c)) | (~a & c);
                    delay_value = last_change - start_time;

                    if(S2 !== last_output && S2 === expected) begin

                        if(S2 == 0 && delay_value > max_fall) begin
                            max_fall = delay_value;
                            fall_from = i;
                            fall_to = j;
                        end

                        if(S2 == 1 && delay_value > max_rise) begin
                            max_rise = delay_value;
                            rise_from = i;
                            rise_to = j;
                        end
                    end
                end
            end
        end

        $display("Functional verification:");
        if(error_count == 0)
            $display("PASS: All 16 combinations correct!");
        else
            $display("FAIL: %0d errors detected", error_count);

        $display("Timing verification:");

        $display("Maximum rise delay: %0.3f ns", max_rise);
        $display("Rise transition: %04b -> %04b",
                 rise_from[3:0], rise_to[3:0]);

        $display("Maximum fall delay: %0.3f ns", max_fall);
        $display("Fall transition: %04b -> %04b",
                 fall_from[3:0], fall_to[3:0]);

        $display("Worst-case delay: %0.3f ns",
                 (max_rise > max_fall) ? max_rise : max_fall);

        $finish;
    end
endmodule
