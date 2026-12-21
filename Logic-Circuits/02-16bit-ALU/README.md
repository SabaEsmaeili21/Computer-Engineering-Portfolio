# 16-bit ALU Design in SystemVerilog

**University of Tehran**  
Electrical and Computer Engineering Department

**Semester:** Fall 1405  
**Assignment:** Computer Assignment 3 – Fundamental Combinational Elements in Verilog

## Overview

This project implements a 16-bit Arithmetic Logic Unit (ALU) using SystemVerilog.

The project explores two different hardware description approaches:

1. **Behavioral Design:** Implementing the ALU using behavioral SystemVerilog constructs (`always` and `case`).
2. **Structural Design:** Designing the ALU at the hardware level, sharing common components between different operations.

Both implementations will be simulated and synthesized using Yosys. Their functionality, hardware utilization, and simulation performance will be compared.

## ALU Specifications

The ALU accepts the following inputs:

| Signal | Width | Description |
|---|---:|---|
| `inM` | 16 bits | Signed input operand M |
| `inN` | 16 bits | Signed input operand N |
| `inC` | 1 bit | Carry input |
| `opc` | 3 bits | Operation code |

Outputs:

| Signal | Description |
|---|---|
| `outW` | 16-bit ALU result |
| `zer` | Result is zero |
| `neg` | Result is negative |
| `grt` | Input M is greater than input N |
| `ovf` | Arithmetic overflow indicator |

### Supported Operations

| Opcode | Operation |
|:---:|---|
| `000` | M + N + C |
| `001` | M + N/5 (approximate) |
| `010` | M + 1 |
| `011` | M × 3 |
| `100` | M AND N |
| `101` | M OR N |
| `110` | NOT M |
| `111` | No operation |

Arithmetic operations must support signed overflow detection and saturation.

## Project Structure

- `src/`: SystemVerilog source files.
- `testbench/`: Simulation testbenches.
- `simulation/`: Simulation results and waveforms.
- `synthesis/`: Yosys netlists and synthesis reports.
- `lib/`: Target standard-cell library (if permitted).

## Tools

- SystemVerilog
- Icarus Verilog / ModelSim (simulation)
- GTKWave (waveform analysis)
- Yosys (logic synthesis)
- Target standard-cell library provided for the assignment


## Author

**Student:** Saba Esmaeili

---

*University of Tehran – Electrical and Computer Engineering Department*
