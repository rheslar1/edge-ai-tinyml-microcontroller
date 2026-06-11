# Hardware Interface Design

## Target MCU Class

The design targets ARM Cortex-M4F or Cortex-M33 class MCUs with enough SRAM for a small TensorFlow Lite Micro tensor arena.

Baseline target:

| Resource | Minimum | Preferred |
| --- | --- | --- |
| CPU | Cortex-M4F at 64 MHz | Cortex-M33 or M55 with DSP/NPU assist |
| Flash | 256 KB | 512 KB or greater |
| SRAM | 64 KB | 128 KB or greater |
| Timers | 1 low-power timer, 1 high-resolution timer | Dedicated sample timer plus profiling timer |
| Buses | I2C or SPI | I2C, SPI, ADC, DMA |
| Debug | SWD | SWD plus RTT logging |

## Sensor Interfaces

| Sensor | Bus | Data | Notes |
| --- | --- | --- | --- |
| 3-axis accelerometer | I2C or SPI | X/Y/Z acceleration | Interrupt-driven data-ready preferred. |
| Vibration front-end | ADC or accelerometer-derived | RMS or raw waveform | DMA improves sample stability. |
| Temperature sensor | I2C, ADC, or internal MCU sensor | Celsius | Used for compensation and diagnostics. |
| Battery monitor | ADC | Millivolts | Used as a runtime safety gate. |

## Adapter Boundary

Target drivers should not leak into domain logic. Hardware code should satisfy small interfaces.

```cpp
class ISensorSource {
 public:
  virtual ~ISensorSource() = default;
  virtual SampleWindow collectWindow(std::size_t requestedSamples) = 0;
};
```

Target adapters:

- `I2cAccelerometerSource`
- `SpiAccelerometerSource`
- `AdcVibrationSource`
- `BatteryMonitor`
- `TargetClock`
- `WatchdogCheckpoint`
- `RttTelemetrySink`
- `BleTelemetrySink`

## Sampling Strategy

Initial sampling profile:

| Parameter | Value |
| --- | --- |
| Window size | 8 to 64 frames |
| Sample period | 125 ms for low-power profile, faster for vibration profile |
| Timestamp source | Monotonic hardware timer |
| Wake source | Sensor data-ready interrupt or low-power timer |
| Missed-sample behavior | Mark frame invalid and reject current inference window |

## Memory Map

Example firmware memory partition:

| Region | Contents |
| --- | --- |
| Bootloader | Secure boot and update recovery. |
| Application text | Firmware code, const tables, and HAL. |
| Model blob | Quantized model array and metadata. |
| Configuration | Device identity, thresholds, sample profile. |
| Event log | Recent diagnostics and anomaly events. |
| SRAM static | Sensor window, feature buffer, tensor arena, telemetry buffer. |
| Stack | RTOS task stacks or bare-metal call stack. |

## Power Modes

| Mode | Behavior |
| --- | --- |
| Active acquisition | Sensor and timer active, CPU may sleep between interrupts. |
| Inference active | CPU/FPU/NPU active, telemetry may remain off. |
| Telemetry active | Radio or serial transport active for short burst. |
| Idle sleep | Sensor interrupt and low-power timer armed. |
| Deep sleep | Used when battery is low or device is not commissioned. |
| Fault sleep | Minimal wake path, preserves diagnostic state. |

## Production Test Hooks

The board should expose:

- SWD pads.
- UART or RTT debug output.
- Sensor self-test command.
- Battery ADC calibration command.
- Model metadata query.
- Inference smoke-test command with synthetic frame injection.
- Manufacturing result frame with pass/fail and issue codes.

