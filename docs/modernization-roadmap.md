# Modernization Roadmap

Note: This file is newly generated AI-assisted planning documentation. It describes possible future work and is not part of the original historical project.

Modernization is intentionally deferred until the historical source has been documented.

## Goals

- keep the historical C source unchanged;
- create a separate modern C++20 implementation;
- separate simulation, rendering, configuration, and output;
- make the simulation runnable without graphics for tests and benchmarks;
- later explore CPU parallelism and possibly CUDA.

## Suggested Stages

1. Verify the local CLion/CMake/C++20 toolchain.
2. Create a minimal C++20 executable with no graphics.
3. Port the simulation state and output format.
4. Add tests for lattice indexing, magnetization, and deterministic random initialization.
5. Add a simple renderer through a replaceable interface.
6. Benchmark a single-threaded version against the historical design intent.
7. Add CPU parallelism after correctness is stable.
8. Explore CUDA only after the CPU data layout is clear.

## Design Boundary

The future modern code should not modify or overwrite `src/final/ISING.C`. A likely location would be a separate directory such as `modern-cpp20/`.
