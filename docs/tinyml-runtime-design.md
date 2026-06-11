# TinyML Runtime Design

## Runtime Pipeline

```text
Sensor Frames -> Window Manager -> Feature Extractor -> Quantizer -> Inference Engine -> Runtime Policy -> Telemetry
```

The runtime intentionally keeps feature extraction, quantization, inference, and policy as independent steps. That makes it possible to test model math without hardware and test hardware sampling without the ML runtime.

## Feature Vector

Initial feature contract:

| Feature | Description | Normalization |
| --- | --- | --- |
| `mean_temperature_c` | Average temperature over the window. | `(temp_c - 25.0) / 20.0` |
| `peak_acceleration_g` | Maximum acceleration magnitude. | `(peak_g - 1.0) / 2.0` |
| `mean_vibration_rms_g` | Average vibration RMS. | `rms_g / 0.5` |
| `battery_voltage_v` | Average battery voltage. | `voltage_v - 3.3` |
| `sample_count` | Number of frames in the window. | `count / 16.0` |

Future model versions may add:

- FFT band energy.
- Crest factor.
- Temperature-compensated vibration features.
- Orientation-invariant acceleration features.
- Rolling baseline deviation.

## Quantization

Initial quantization profile:

| Parameter | Value |
| --- | --- |
| Tensor type | int8 |
| Scale | 0.015625 |
| Zero point | 0 |
| Range | -128 to 127 |

The quantizer must clamp out-of-range inputs and expose test coverage for saturation behavior.

## Inference Engine Contract

The inference engine returns:

- Predicted label.
- Normal score.
- Anomaly score.
- Confidence.
- Estimated latency.
- Tensor arena bytes used.

Target backends:

| Backend | Use Case |
| --- | --- |
| Host linear model | Deterministic design and CI testing. |
| TensorFlow Lite Micro | Portable Cortex-M deployment. |
| CMSIS-NN | Optimized Arm inference kernels. |
| Vendor NPU wrapper | Higher-end Cortex-M55 or vendor accelerator path. |

## Model Metadata

The model shall provide:

| Field | Purpose |
| --- | --- |
| `name` | Human-readable model identity. |
| `version` | Release compatibility and telemetry correlation. |
| `labels` | Output class mapping. |
| `input_count` | Feature/tensor compatibility check. |
| `scale` and `zero_point` | Quantization compatibility. |
| `anomaly_threshold` | Policy threshold. |
| `tensor_arena_budget_bytes` | SRAM budget check. |
| `estimated_flash_bytes` | Flash budget check. |
| `latency_budget_us` | Runtime timing check. |

## Runtime Policy

Policy is separate from inference so the model can warn without blindly controlling device state.

Policy gates:

- Reject incomplete windows.
- Reject invalid sensor frames.
- Reject low battery.
- Reject model metadata mismatch.
- Reject tensor arena over-budget.
- Warn on latency over-budget.
- Warn on anomaly detection.
- Queue telemetry when transport is unavailable.

## Telemetry Contract

Diagnostic JSON form for development:

```json
{
  "deviceId": "tinyml-node-001",
  "firmwareVersion": "0.1.0",
  "modelVersion": "1.0.0",
  "accepted": true,
  "label": "normal",
  "confidence": 0.91,
  "anomalyScore": 0.09,
  "latencyUs": 1355,
  "arenaBytes": 4576,
  "issues": []
}
```

Production telemetry can be CBOR or a fixed binary frame with the same semantic fields.

