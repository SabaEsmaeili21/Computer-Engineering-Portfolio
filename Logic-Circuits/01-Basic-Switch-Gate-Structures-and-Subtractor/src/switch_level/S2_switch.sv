`timescale 1ns/1ps
module S2_switch (
    input wire a, b, c, d,
    output wire S2
);
    supply1 VDD;
    supply0 GND;

    wire nc, nd;
    wire p1, p2, p3;
    wire n1, n2;

    // Input inverters (switch-level)
    pmos #(8,7,9) Pc(nc, VDD, c);
    nmos #(3,5,7) Nc(nc, GND, c);

    pmos #(8,7,9) Pd(nd, VDD, d);
    nmos #(3,5,7) Nd(nd, GND, d);

    // PULL-UP NETWORK

    // Branch 1: b -- nd -- (a || nc)
    pmos #(8,7,9) P1(p1, VDD, b);
    pmos #(8,7,9) P2(p2, p1, nd);
    pmos #(8,7,9) P3(S2, p2, a);
    pmos #(8,7,9) P4(S2, p2, nc);

    // Branch 2: a -- nc
    pmos #(8,7,9) P5(p3, VDD, a);
    pmos #(8,7,9) P6(S2, p3, nc);

    // PULL-DOWN NETWORK

    // First group: b || nd || (a -- nc)
    nmos #(3,5,7) N1(S2, n1, b);
    nmos #(3,5,7) N2(S2, n1, nd);
    nmos #(3,5,7) N3(S2, n2, a);
    nmos #(3,5,7) N4(n2, n1, nc);

    // Second group: a || nc
    nmos #(3,5,7) N5(n1, GND, a);
    nmos #(3,5,7) N6(n1, GND, nc);

endmodule
