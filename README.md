# Ising2D (DOS / DJGPP, 1998)

Historical 2D Ising model simulation written in C for DOS-era DJGPP/GO32 and GRX SVGA graphics.

This is a preserved personal programming artifact, not a modernized rewrite. The current repository presents the final historical source in a simplified reading layout, plus retrospective documentation for technical context.

## Why this is interesting

The program simulates a two-dimensional Ising spin lattice and records magnetization over time and temperature. The technically interesting part is not the user interface, but the low-level data representation and update step:

- spins are stored as one bit per lattice site, with 32 spins packed into one `unsigned int`;
- neighbor relations are computed with bitwise operations;
- periodic boundary conditions are handled inside the packed representation;
- random bits are generated through a combination of an IBM-style linear congruential generator and a Kirkpatrick-Stoll style shift-register field;
- the simulation was designed for large lattices and DOS-era 486-class hardware.

The source comments report about 14.4 million lattice points per second on a 486DX4 133 MHz system.

## Historical context

The code was written in early 1998. The build scripts point to DJGPP/GO32, GCC, GRX graphics, and a DOS extender workflow:

```text
gcc -v ising.c -lm -lgrx -o ising
go32 ising
```

The program opens an 800x600 SVGA graphics mode and writes tabular output files containing `time`, magnetization `m`, and temperature `T`.

## Repository structure

- `original/` contains the preserved ZIP archive.
- `src/final/` contains the final historical C source and small DOS batch files for reading in a modern editor.
- `src/legacy-versions/` contains earlier `ISING.C` versions copied out for comparison.
- `sample-output/` contains a small selection of historical run scripts and result files.
- `legacy-build-artifacts/` contains historical binary/document files separated from source.
- `docs/` contains retrospective technical notes.

## Suggested reading path

- `src/final/ISING.C` - final historical source.
- `docs/technical-notes.md` - compact explanation of the simulation structure.
- `src/legacy-versions/` - rough evolution from fixed parameters to command-line runs.
- `sample-output/K5120/S4.BAT` - example of automated temperature sweeps around the critical region.

## Status

Historical source archive. No modern build is provided in this first repository pass.

A future C++20 refactoring may be added separately after the original material is documented and the local CLion/toolchain setup has been checked.
