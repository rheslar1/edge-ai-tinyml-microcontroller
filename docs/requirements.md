# Requirements

## Functional Requirements

| ID | Requirement | Verification |
| --- | --- | --- |
| FR-001 | The device shall collect fixed-size sensor windows from motion, vibration, temperature, and battery sources. | Unit tests and hardware sensor logs. |
| FR-002 | The device shall reject an inference window when any required sensor sample is invalid. | Sensor-dropout scenario test. |
| FR-003 | The device shall compute a deterministic feature vector from each complete sample window. | Feature extractor unit tests. |
| FR-004 | The device shall quantize features into int8 tensor values using model-provided scale and zero point. | Quantizer unit tests. |
| FR-005 | The device shall run an on-device anomaly model and produce normal and anomaly scores. | Inference scenario tests. |
| FR-006 | The device shall publish telemetry for accepted inference results. | Telemetry encoder tests and transport capture. |
| FR-007 | The device shall publish or retain diagnostic issue codes for rejected inference windows. | Failure scenario tests. |
| FR-008 | The device shall support at least nominal, anomaly, low-battery, and sensor-dropout test scenarios. | Host scenario runner. |
| FR-009 | The device shall expose firmware, model, and configuration versions in diagnostics. | Telemetry inspection. |
| FR-010 | The device shall support a manufacturing self-test path. | Production fixture test. |

## Non-Functional Requirements

| ID | Requirement | Target |
| --- | --- | --- |
| NFR-001 | Inference latency shall remain below the configured budget. | 2400 us initial budget. |
| NFR-002 | Tensor arena usage shall remain below the configured SRAM allocation. | 8192 bytes initial budget. |
| NFR-003 | Model and inference runtime footprint shall remain below flash budget. | 65536 bytes initial budget. |
| NFR-004 | The firmware shall operate without heap allocation in target hot paths. | Static or fixed-capacity buffers. |
| NFR-005 | Telemetry payloads shall be compact enough for low-bandwidth transports. | Event payload under 256 bytes in binary form. |
| NFR-006 | Unit tests shall run without target hardware. | CMake/CTest on Linux CI runner. |
| NFR-007 | Target-specific code shall be isolated behind adapters. | Dependency inversion review. |

## Safety And Robustness Requirements

| ID | Requirement | Rationale |
| --- | --- | --- |
| SR-001 | Low battery shall prevent trusted inference output. | Avoid brownout-corrupted readings or flash writes. |
| SR-002 | Sensor dropout shall reject the active window. | Avoid false confidence from incomplete input. |
| SR-003 | Model/runtime metadata mismatch shall block inference. | Prevent wrong tensor layout or threshold use. |
| SR-004 | Watchdog checkpoints shall distinguish acquisition, inference, and telemetry hangs. | Faster root cause after reset. |
| SR-005 | Fault handling shall enter a safe low-power or maintenance state. | Preserve device and evidence. |

## Security Requirements

| ID | Requirement | Verification |
| --- | --- | --- |
| SEC-001 | Firmware images shall be signed before field deployment. | Bootloader acceptance tests. |
| SEC-002 | Model artifacts shall be versioned and covered by release integrity metadata. | Release manifest inspection. |
| SEC-003 | Device identity shall not be hardcoded in source. | Provisioning test. |
| SEC-004 | Debug commands shall be disabled or access-controlled in production builds. | Build configuration review. |
| SEC-005 | Telemetry shall support authenticated transport when connected to a gateway. | Integration test. |

## Traceability Matrix

| Design Area | Requirements |
| --- | --- |
| Sensor acquisition | FR-001, FR-002, SR-002 |
| Feature and quantization pipeline | FR-003, FR-004, NFR-004 |
| Inference engine | FR-005, NFR-001, NFR-002, NFR-003 |
| Runtime policy | FR-007, SR-001, SR-003, SR-005 |
| Telemetry | FR-006, FR-009, NFR-005, SEC-005 |
| CI and host model | FR-008, NFR-006 |
| Production readiness | FR-010, SR-004, SEC-001, SEC-002 |

