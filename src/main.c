#include <stdio.h>
#include <stddef.h>

typedef struct {
  const char *title;
  const char *summary;
  const char *evidence_target;
  const char *tags[8];
  size_t tag_count;
} project_profile_t;

static const project_profile_t profile = {
  "Edge AI / TinyML Microcontroller",
  "TensorFlow Lite for Microcontrollers model deployed on an MCU with quantization, memory profiling, inference timing, and RAM/flash optimization notes.",
  "Model deployment under embedded constraints, measurable optimization work, and useful on-device intelligence without cloud dependence.",
  {
  "TFLite Micro",
  "Cortex-M",
  "Quantization",
  "Memory profiling",
  "CMSIS-NN",
  "Edge inference"
  },
  6u
};

int main(void) {
  printf("%s\n", profile.title);
  printf("Summary: %s\n", profile.summary);
  printf("Evidence target: %s\n", profile.evidence_target);
  printf("Stack:");

  for (size_t index = 0; index < profile.tag_count; ++index) {
    printf(" %s%s", profile.tags[index], index + 1u == profile.tag_count ? "" : ",");
  }

  printf("\n");
  return 0;
}
