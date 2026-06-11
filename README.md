# Edge AI / TinyML Microcontroller

Detailed design package for a Cortex-M class TinyML sensor node that performs local anomaly detection from motion, vibration, temperature, and battery telemetry.

This repository currently defines the system architecture, firmware boundaries, model-runtime contract, validation strategy, and implementation roadmap for a production-ready embedded AI node.

## Design Artifacts

| Document | Purpose |
| --- | --- |
| [System Design](docs/system-design.md) | End-to-end architecture, runtime flow, component responsibilities, state machine, and failure model. |
| [Requirements](docs/requirements.md) | Functional, non-functional, safety, security, and traceability requirements. |
| [Hardware Interface Design](docs/hardware-interface-design.md) | MCU, sensors, buses, power modes, memory map, and target adapter boundaries. |
| [TinyML Runtime Design](docs/tinyml-runtime-design.md) | Feature extraction, quantization, inference, model metadata, memory budget, and telemetry contract. |
| [Validation Plan](docs/validation-plan.md) | Host, hardware, ML, power, security, and manufacturing validation strategy. |
| [Implementation Roadmap](docs/implementation-roadmap.md) | Phased plan from host model to target firmware and production test. |
| [Full UML Draw.io](docs/diagrams/full-system-uml.drawio) | Editable full-system diagram. |
| [Full UML PNG](docs/diagrams/full-system-uml.png) | Rendered diagram for quick review. |

## Target Product Shape

- MCU: ARM Cortex-M4F or Cortex-M33 class device.
- Sensors: 3-axis accelerometer, optional vibration front-end, temperature sensor, battery monitor.
- Runtime: periodic sampling, feature extraction, int8 inference, policy gating, compact telemetry.
- ML profile: quantized anomaly detector suitable for TensorFlow Lite Micro or CMSIS-NN acceleration.
- Deployment: signed firmware image, rollback-safe update path, deterministic diagnostics, manufacturing self-test.

## Current Scope

The repo is design-first. The next implementation phase should add the host-buildable C++17 reference runtime described in the design docs, followed by target hardware adapters.

<!-- DESIGN_PACKAGE_START -->
## Detailed Design Package

This repository includes a structured design package for **Edge AI / TinyML Microcontroller**. The package captures the system boundary, runtime flow, hardware/software interfaces, validation strategy, and implementation roadmap.

| Artifact | Link |
| --- | --- |
| Design Index | [docs/design/README.md](docs/design/README.md) |
| System Design | [docs/design/system-design.md](docs/design/system-design.md) |
| Requirements | [docs/design/requirements.md](docs/design/requirements.md) |
| Interface Control | [docs/design/interface-control.md](docs/design/interface-control.md) |
| Runtime Design | [docs/design/runtime-design.md](docs/design/runtime-design.md) |
| Validation Plan | [docs/design/validation-plan.md](docs/design/validation-plan.md) |
| Implementation Roadmap | [docs/design/implementation-roadmap.md](docs/design/implementation-roadmap.md) |
| Draw.io UML | [docs/design/diagrams/system-design.drawio](docs/design/diagrams/system-design.drawio) |
| PNG UML | [docs/design/diagrams/system-design.png](docs/design/diagrams/system-design.png) |
<!-- DESIGN_PACKAGE_END -->
