# Edge AI / TinyML Microcontroller System Design

## 1. Executive Summary

The Edge AI / TinyML Microcontroller is a low-power embedded device that captures local sensor windows, extracts compact features, runs an int8 anomaly model on-device, gates the result through runtime safety policy, and publishes compact telemetry to a host, gateway, BLE client, or industrial edge service.

The design favors a clean separation between deterministic firmware orchestration and replaceable target adapters. The same domain model should build on a desktop CI runner with scripted sensor frames and later run on a Cortex-M target with ADC, I2C, SPI, DMA, RTOS queue, and hardware timer adapters.

## 2. System Goals

- Detect vibration or motion anomalies locally without a cloud round trip.
- Keep inference memory and latency within Cortex-M class budgets.
- Preserve deterministic behavior during low battery, sensor dropout, model mismatch, and telemetry failure.
- Make the ML model version, quantization parameters, threshold, and tensor arena budget explicit runtime metadata.
- Keep host simulation, unit testing, and target firmware aligned through narrow interfaces.
- Produce documentation and evidence that can support portfolio review, code review, and hardware bring-up.

## 3. System Context

The node sits at the edge of a monitored asset. It samples local physical signals and emits a summarized inference result.

Primary external actors:

| Actor | Interaction |
| --- | --- |
| Physical asset | Produces motion, vibration, and temperature signals. |
| Commissioning tool | Sets sample period, threshold profile, device identity, and telemetry mode. |
| Edge gateway | Receives compact telemetry and forwards events. |
| Firmware update service | Provides signed application and model updates. |
| Production test fixture | Exercises self-test, sensor readout, inference, and telemetry paths. |

## 4. Major Components

| Component | Responsibility | Target Implementation |
| --- | --- | --- |
| Boot and platform layer | Clock setup, watchdog, memory initialization, secure boot handoff. | Vendor HAL, startup file, linker script, bootloader contract. |
| Sensor acquisition | Collect timestamped frames from accelerometer, vibration, temperature, and battery channels. | I2C/SPI/ADC/DMA adapter or RTOS queue. |
| Window manager | Maintains a fixed-size ring buffer and exposes complete inference windows. | Static ring buffer with monotonic timestamping. |
| Feature extractor | Converts raw samples into normalized model inputs. | Fixed-point or float DSP depending on MCU FPU. |
| Quantizer | Maps features into int8 tensors using model metadata. | Scale and zero point generated with the model. |
| Inference engine | Runs the TinyML model and returns scores. | TensorFlow Lite Micro, CMSIS-NN, or vendor NPU wrapper. |
| Runtime policy | Decides whether the inference result is safe to use. | Battery, sensor, memory, latency, and model-version checks. |
| Telemetry encoder | Creates compact status/event payloads. | CBOR, JSON for diagnostics, protobuf, or fixed binary frame. |
| Telemetry transport | Sends result to host or gateway. | UART, RTT, BLE, CAN, MQTT bridge, or flash-backed queue. |
| Diagnostics | Captures self-test and field evidence. | Shell command, log ring, manufacturing report, fault counters. |

## 5. Runtime Flow

1. Boot verifies the application image and initializes clocks, watchdog, and peripherals.
2. Platform layer loads persisted configuration and model metadata.
3. Sensors are probed and self-tested.
4. The scheduler starts periodic sample capture.
5. Samples are appended to the window ring buffer.
6. A complete window triggers feature extraction.
7. Features are normalized and quantized to int8 tensor input.
8. The inference engine produces normal/anomaly scores.
9. Runtime policy evaluates battery voltage, sensor health, timing, model compatibility, and memory limits.
10. Accepted results are encoded as telemetry.
11. Rejected results are logged with stable issue codes and a safe process state.

## 6. State Machine

| State | Entry Condition | Exit Condition | Failure Exit |
| --- | --- | --- | --- |
| `Boot` | Reset or wake. | Platform initialized. | `Fault` on boot validation failure. |
| `SelfTest` | Clock, GPIO, buses, and metadata ready. | Sensors and memory pass. | `Degraded` or `Fault`. |
| `IdleSleep` | No window due. | Timer or interrupt wake. | `Fault` on watchdog or clock fault. |
| `AcquireWindow` | Sample period elapsed. | Window complete. | `Degraded` on dropout or bus error. |
| `ExtractFeatures` | Window complete. | Feature vector ready. | `Fault` on invalid feature math. |
| `Infer` | Tensor input ready. | Scores ready. | `Fault` on model runtime failure. |
| `PolicyGate` | Scores and metadata ready. | Accepted or rejected result. | `Degraded` or `Fault`. |
| `Publish` | Result encoded. | Telemetry sent or queued. | `Degraded` on transport failure. |
| `Degraded` | Recoverable runtime issue. | Recovery or next window. | `Fault` if issue persists. |
| `Fault` | Critical unrecoverable issue. | Watchdog reset or maintenance command. | None. |

## 7. Data Model

### Sensor Frame

| Field | Type | Notes |
| --- | --- | --- |
| `timestamp_ms` | uint64 | Monotonic timestamp from hardware timer. |
| `accel_x_g` | float or Q format | X-axis acceleration. |
| `accel_y_g` | float or Q format | Y-axis acceleration. |
| `accel_z_g` | float or Q format | Z-axis acceleration. |
| `temperature_c` | float or Q format | Ambient or board temperature. |
| `vibration_rms_g` | float or Q format | RMS value over sub-window. |
| `battery_mv` | uint16 | Battery voltage at sample time. |
| `valid` | bool | False when CRC, timeout, or range check failed. |

### Inference Report

| Field | Purpose |
| --- | --- |
| Device identity | Correlates telemetry with provisioned node. |
| Model name/version | Detects stale or mismatched model deployment. |
| Feature summary | Enables offline triage without raw-sample upload. |
| Normal/anomaly score | Primary inference output. |
| Policy decision | Accepted, warning, rejected, or critical fault. |
| Issue codes | Stable machine-readable diagnostics. |
| Resource estimates | Latency, arena usage, flash footprint. |

## 8. Failure Model

| Issue Code | Severity | Handling |
| --- | --- | --- |
| `SENSOR_PROBE_FAILED` | Critical | Block normal operation and expose manufacturing failure. |
| `SENSOR_DROPOUT` | Critical | Reject current inference window. |
| `WINDOW_UNDERRUN` | Critical | Reject incomplete inference window. |
| `LOW_BATTERY` | Critical | Skip inference or publish low-power warning, then sleep. |
| `MODEL_VERSION_MISMATCH` | Critical | Reject inference and request update. |
| `ARENA_BUDGET_EXCEEDED` | Critical | Refuse model startup. |
| `LATENCY_BUDGET_WARNING` | Warning | Publish warning and continue if still safe. |
| `ANOMALY_DETECTED` | Warning | Publish event and retain recent evidence. |
| `TELEMETRY_BACKPRESSURE` | Warning | Queue or drop according to configured policy. |
| `WATCHDOG_RECOVERY` | Warning | Publish reset reason after reboot. |

## 9. C++ Design Principles

The implementation should use C++17 with conservative embedded allocation behavior.

- Domain logic depends on interfaces, not vendor HAL symbols.
- Adapter implementations own target-specific APIs.
- Hot-path buffers are fixed-capacity where possible.
- Runtime metadata is immutable after startup.
- Policy checks use stable issue codes.
- Tests use scripted adapters that satisfy the same interfaces as target adapters.

Recommended interfaces:

| Interface | Methods |
| --- | --- |
| `ISensorSource` | `collectWindow(requestedSamples)` |
| `IFeatureExtractor` | `extract(frames)` |
| `IQuantizer` | `quantize(features)` |
| `IInferenceEngine` | `run(tensor)`, `metadata()` |
| `IAnomalyPolicy` | `evaluate(frames, inference, metadata)` |
| `ITelemetrySink` | `publish(payload)` |
| `IClock` | `nowMs()`, `sleepUntil()` |
| `IWatchdog` | `kick()`, `recordCheckpoint()` |

## 10. Deployment Boundary

The ML model is part of the firmware release artifact. A production build should package:

- Application firmware image.
- Model data array.
- Model metadata manifest.
- Quantization spec.
- Threshold profile.
- Signed release metadata.
- CI test evidence.
- Hardware validation report.

