# Implementation Roadmap

## Phase 1: Host Reference Runtime

- Add C++17 CMake project.
- Define domain value types for frames, features, tensors, metadata, inference results, and reports.
- Implement scripted sensor source.
- Implement statistical feature extractor.
- Implement symmetric int8 quantizer.
- Implement deterministic host inference engine.
- Implement runtime policy gates.
- Implement JSON telemetry encoder.
- Add CTest unit coverage.

## Phase 2: Target Firmware Skeleton

- Add board startup notes and linker map.
- Add HAL or vendor SDK integration boundary.
- Add hardware timer and watchdog adapters.
- Add I2C/SPI/ADC sensor source adapters.
- Add fixed-capacity buffers for target hot paths.
- Add debug command surface for manufacturing tests.

## Phase 3: TinyML Integration

- Train or import anomaly model.
- Generate int8 TFLite model.
- Add model metadata manifest.
- Add TFLM interpreter wrapper.
- Add CMSIS-NN optimized build option.
- Compare host reference outputs with target outputs.

## Phase 4: Power And Reliability

- Add sleep-state manager.
- Add data-ready interrupt wake path.
- Add battery threshold profiles.
- Add event log in flash or retained RAM.
- Measure active, inference, telemetry, idle, and deep sleep current.

## Phase 5: Security And Update

- Add signed firmware release manifest.
- Add model artifact integrity metadata.
- Add bootloader compatibility notes.
- Add rollback-safe update plan.
- Add production/debug access policy.

## Phase 6: Production Evidence

- Add manufacturing self-test command.
- Add fixture script.
- Add sample production report.
- Add latency and power captures.
- Add hardware photos and wiring diagrams.
- Add release checklist.

