# Edge AI / TinyML Microcontroller

TensorFlow Lite for Microcontrollers model deployed on an MCU with quantization, memory profiling, inference timing, and RAM/flash optimization notes.

## Portfolio Purpose

This repository is an Embedded Systems project scaffold for the Rheslar portfolio. It is designed to become a hardware-backed project with build output, validation logs, and reviewable implementation evidence.

## Stack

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
python -m unittest discover -s tests
```

## Implementation Slices

- Native starter executable that exposes the project identity, stack, and validation target.
- Architecture document with control boundaries, data flow, safety assumptions, and evidence plan.
- Unit smoke test that keeps source, docs, and CI files present as the repo grows.
- GitHub Actions workflow for configure, build, executable smoke run, and repository validation.

## Evidence Target

Model deployment under embedded constraints, measurable optimization work, and useful on-device intelligence without cloud dependence.

## Remote

Intended public repository: https://github.com/rheslar1/edge-ai-tinyml-microcontroller
