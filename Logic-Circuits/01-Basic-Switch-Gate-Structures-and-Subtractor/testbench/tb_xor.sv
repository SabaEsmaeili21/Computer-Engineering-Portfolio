`timescale 1ns / 1ps
module tb_xor;
    reg b, d;
    wire S0;

    reg expected;

    integer i, j;
    integer error_count = 0;

    integer rise_from = 0, rise_to = 0;
    integer fall_from = 0, fall_to = 0;
    real max_rise = 0, max_fall = 0;
    real delay_value;

    real last_change, start_time;
    reg last_output;
    xor_switch dut(
        .b(b),
        .d(d),
        .S0(S0)
    );

    always @(S0)
        last_change = $realtime;

    initial begin

        for(i = 0; i < 4; i++) begin
            {d, b} = i;
            #100;
            expected = (~d & b) | (d & ~b);
            $display("%0t\t %b %b | %b | %b", $time, d, b, S0, expected);

                if(S0 !== expected) begin
                    $display("Mismatch!\n");
                    error_count++;
                end
        end

        for(i = 0; i < 4; i++) begin
            for(j = 0; j < 4; j++) begin

                // Skip transitions that are not SIC
                if ((i ^ j) == 1 || (i ^ j) == 2) begin

                    // initial combination
                    {b, d} = i;
                    #100;

                    start_time = $realtime;
                    last_output = S0;

                    // new combination
                    {b, d} = j;
                    #100;

                    expected = (~d & b) | (d & ~b);
                    delay_value = last_change - start_time;

                    if(S0 !== last_output && S0 === expected) begin
                        if(S0 == 0 && delay_value > max_fall) begin
                            max_fall = delay_value;
                            fall_from = i;
                            fall_to = j;
                        end

                        if(S0 == 1 && delay_value > max_rise) begin
                            max_rise = delay_value;
                            rise_from = i;
                            rise_to = j;
                        end
                    end
                end
            end
        end

    $display("Functional verification:\n");
    if (error_count == 0) $display("PASS: All 4 combinations correct!");
    else $display("FAIL: %0d errors detected", error_count);

    $display("Timing verification:\n");
    $display("Maximum rise delay: %0.3f ns", max_rise);
    $display("Rise transition: %02b -> %02b", rise_from[1:0], rise_to[1:0]);

    $display("Maximum fall delay: %0.3f ns", max_fall);
    $display("Fall transition: %02b -> %02b", fall_from[1:0], fall_to[1:0]);

    $display("Worst-case delay: %0.3f ns", (max_rise > max_fall) ? max_rise : max_fall);


    $finish;
    end
endmodule
