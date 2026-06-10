# Edge AI / TinyML Microcontroller

TensorFlow Lite for Microcontrollers model deployed on an MCU with quantization, memory profiling, inference timing, and RAM/flash optimization notes.

## Portfolio Purpose

This repository is an Embedded Systems project scaffold for the Rheslar portfolio. It is designed to become a hardware-backed project with build output, validation logs, and reviewable implementation evidence.

All generated Embedded Systems repos are C++17-first and are framed around C++ design patterns and SOLID design principles.

## Stack

- C++17
- C++ Design Patterns
- SOLID
- TFLite Micro
- Cortex-M
- Quantization
- Memory profiling
- CMSIS-NN
- Edge inference

## Quick Start

```bash
cmake -S . -B build
cmake --build build
./build/edge_ai_tinyml_microcontroller
ctest --test-dir build --output-on-failure
```

## Implementation Slices

- C++17 starter executable that exposes the project identity, stack, and validation target.
- Small strategy-style readiness check that keeps the scaffold aligned with C++ design patterns.
- Architecture document with control boundaries, data flow, safety assumptions, and evidence plan.
- CTest smoke test that keeps source, docs, and CI files present as the repo grows.
- GitHub Actions workflow for configure, build, executable smoke run, and repository validation.

## Evidence Target

Model deployment under embedded constraints, measurable optimization work, and useful on-device intelligence without cloud dependence.

## Remote

Intended public repository: https://github.com/rheslar1/edge-ai-tinyml-microcontroller
