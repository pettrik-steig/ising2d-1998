# Technical Notes

Note: This file is newly generated AI-assisted documentation added during repository preparation. It is not part of the original historical source.

## Program Purpose

`ISING.C` implements a two-dimensional Ising model simulation. It initializes a square lattice of spins, repeatedly updates the lattice, plots a visual snapshot through GRX graphics, and writes magnetization values to a text file.

The output format is simple:

```text
time m T
```

where `time` is the simulated step count, `m` is magnetization, and `T` is temperature.

## Toolchain

The batch files indicate a DOS/DJGPP workflow:

- `gcc -v ising.c -lm -lgrx -o ising`
- `go32 ising`
- GRX graphics with an 800 x 600 SVGA mode
- `SETGO32.BAT` points to a Tseng ET4000 style GRX driver path

This repository does not try to reproduce that environment.

## Data Representation

The central performance decision is the packed spin representation. Each spin is one bit, and each `unsigned int` stores 32 lattice sites. The code comments identify:

- `0x00000001` as an up spin
- `0x00000000` as a down spin
- `0x80000000` as the first spin in a packed word
- `0x00000001` as the last spin in a packed word

This is a compact representation for large lattices. It also lets the update step work on 32 spins in parallel with ordinary integer bit operations.

## Simulation Step

`SpinStep()` is the performance-critical routine. It:

- establishes periodic boundary conditions at the top and bottom of the lattice;
- handles left/right wrapping across packed 32-bit words;
- derives neighbor classes through bitwise XOR, AND, and NOT operations;
- chooses the next spin state using precomputed probability masks.

The code is deliberately low-level. It is closer to a bit-parallel numerical kernel than to a straightforward textbook implementation.

## Randomness

The program combines two random mechanisms:

- an IBM-style linear congruential generator using multiplier `65539`;
- a 256-entry Kirkpatrick-Stoll style field updated by XORing delayed positions.

Later versions add `IBMs`, an extra initialization offset for the IBM generator, so repeated batch runs can use different random starts.

## Version Development

The archive contains several source versions:

- `V1` uses mostly compile-time parameters.
- `V2` adds command-line parameters such as lattice size, temperature, number of output frames, step count, and output file name.
- `V3` adds an `IBMs` argument for random initialization variation.
- The final root-level `ISING.C` adds `Pspin`, the initial probability of an up spin.

This evolution suggests the project moved from an interactive/single-run experiment toward scripted numerical runs.

## Historical Runs

The `K5120`, `K7680`, and `K10240` directories in the archive contain batch scripts and result files for large lattices. The `S4.BAT` scripts sweep temperatures close to the known critical region of the 2D Ising model, for example around `2.269`.

That makes the project more than a graphics demo: it preserves a small computational experiment with generated data.

## Preservation Policy

The historical files in `src/`, `sample-output/`, and `legacy-build-artifacts/` are copied for reading and should remain unchanged. Future modernization should be added separately so the original artifact remains understandable.
