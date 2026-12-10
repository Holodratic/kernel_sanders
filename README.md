[![Kernel_Sanders CI](https://github.com/holodratic/Kernel_Sanders/actions/workflows/verify-isa.yml/badge.svg)](https://github.com/holodratic/Kernel_Sanders/actions/workflows/verify-isa.yml)

# Kernel_Sanders

Deterministic **0-FP, 0-divq, 0-malloc** C++17 bare-metal arithmetic and bitwise utility kernels, continuously audited via `objdump -d` in GitHub Actions.

## Contents
- `src/deterministic_primitives.cpp` — Branchless saturating arithmetic (`hs_sat_add_u64`, `hs_sat_sub_u64`), clamping (`hs_clamp_i64`, `hs_abs_i64`), shift midpoint (`hs_midpoint_u64`), Q16.16 multiply (`hs_q16_mul`), SWAR popcount (`hs_popcount_u64`), and monotonic window guard.

## Quickstart & Local Verification
```bash
g++ -O3 -std=c++17 -mno-sse -mno-avx -shared -fPIC src/deterministic_primitives.cpp -o /tmp/kernel.so
objdump -d /tmp/kernel.so | grep -E '\b(div|idiv|divq|idivq|divl|idivl|xmm|ymm|zmm)\b'
```

## License
MIT License — Copyright (c) 2026 Holodratic ([holodratic.com](https://holodratic.com)).
