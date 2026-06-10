#include <array>
#include <cassert>
#include <string_view>

class IReadinessRule {
 public:
  virtual ~IReadinessRule() = default;
  virtual bool passes(std::string_view evidenceTarget) const = 0;
};

class RequiredEvidenceRule final : public IReadinessRule {
 public:
  bool passes(std::string_view evidenceTarget) const override {
    return !evidenceTarget.empty();
  }
};

struct ProjectProfile {
  std::string_view title;
  std::string_view summary;
  std::string_view evidenceTarget;
  std::array<std::string_view, 9> tags;
};

constexpr ProjectProfile profile{
  "Edge AI / TinyML Microcontroller",
  "TensorFlow Lite for Microcontrollers model deployed on an MCU with quantization, memory profiling, inference timing, and RAM/flash optimization notes.",
  "Model deployment under embedded constraints, measurable optimization work, and useful on-device intelligence without cloud dependence.",
  {
    "C++17",
    "C++ Design Patterns",
    "SOLID",
    "TFLite Micro",
    "Cortex-M",
    "Quantization",
    "Memory profiling",
    "CMSIS-NN",
    "Edge inference"
  }
};

int main() {
  const RequiredEvidenceRule rule;
  assert(!profile.title.empty());
  assert(!profile.summary.empty());
  assert(rule.passes(profile.evidenceTarget));
  assert(profile.tags[0] == "C++17");
  return 0;
}
