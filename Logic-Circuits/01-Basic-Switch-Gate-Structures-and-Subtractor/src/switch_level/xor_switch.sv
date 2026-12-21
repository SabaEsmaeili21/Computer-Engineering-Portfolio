`timescale 1ns/1ps

module xor_switch(input b , d, output S0);
    supply0 GND;
    supply1 VDD;

    wire nd, nb;
    wire p1, p2, n1, n2;

    // invertors
    nmos #(3,5,7) Nd(nd, GND, d);
    pmos #(8,7,9) Pd(nd, VDD, d);
    nmos #(3,5,7) Nb(nb, GND, b);
    pmos #(8,7,9) Pb(nb, VDD, b);

    // pull-down
    // right branch
    nmos #(3,5,7) N1(S0, n2, nd);
    nmos #(3,5,7) N2(n2, GND, nb);
    // left branch
    nmos #(3,5,7) N3(S0, n1, d);
    nmos #(3,5,7) N4(n1, GND, b);

    // pull-up
    // right branch
    pmos #(8,7,9) P1(p2, VDD, d);
    pmos #(8,7,9) P2(S0, p2, nb);
    //left branch
    pmos #(8,7,9) P3(p1, VDD, nd);
    pmos #(8,7,9) P4(S0, p1, b);


endmodule
