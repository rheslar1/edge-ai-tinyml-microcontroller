# Validation Plan

## 1. Host Validation

Host validation proves deterministic logic before target hardware is attached.

| Test Area | Evidence |
| --- | --- |
| Build | CMake configure and native compiler output. |
| Unit tests | Feature extraction, quantization, inference score, policy decisions. |
| Scenario tests | Nominal, anomaly, low battery, sensor dropout, model mismatch. |
| Telemetry tests | Payload fields, issue codes, accepted/rejected status. |
| Static checks | Compiler warnings, formatting, optional clang-tidy. |

## 2. Target Hardware Validation

| Test Area | Evidence |
| --- | --- |
| Boot | Reset reason, image version, watchdog state. |
| Sensor probe | I2C/SPI ACK, device ID, self-test result. |
| Sampling | Timestamp jitter, window completeness, data-ready interrupt behavior. |
| Inference latency | Cycle counter, GPIO pulse, or trace event. |
| Memory | Tensor arena high-water mark, stack high-water mark. |
| Power | Active current, sleep current, inference burst current. |
| Telemetry | Captured UART/RTT/BLE/gateway payload. |

## 3. ML Validation

| Validation | Description |
| --- | --- |
| Dataset split | Keep train, validation, and hardware replay sets separate. |
| Quantization check | Compare float and int8 model accuracy. |
| Threshold sweep | Choose anomaly threshold from precision/recall tradeoff. |
| Edge cases | Low battery, temperature extremes, sensor saturation, missing samples. |
| Drift monitoring | Capture false positives and false negatives for model update planning. |

## 4. Safety And Failure Validation

| Failure | Expected Result |
| --- | --- |
| Low battery | Inference result rejected, low-power path entered. |
| Sensor dropout | Window rejected and issue code retained. |
| Model mismatch | Inference blocked before runtime call. |
| Tensor arena overflow | Startup or model load rejected. |
| Telemetry unavailable | Event queued or counted, runtime continues if safe. |
| Watchdog reset | Reset reason and last checkpoint retained. |

## 5. Production Test

Manufacturing fixture should run:

1. Firmware version query.
2. Board identity read.
3. Sensor device ID read.
4. Sensor self-test.
5. Battery ADC calibration check.
6. Synthetic inference smoke test.
7. Telemetry loopback.
8. Low-power mode current check.
9. Signed image verification status.
10. Final pass/fail report.

