![Verify 0-FP / 0-divq ISA](https://github.com/holodratic/Kernel_Sanders/actions/workflows/verify-isa.yml/badge.svg)

# Kernel_Sanders

Deterministic **0-FP, 0-divq, 0-malloc** C++17 bare-metal arithmetic and bitwise utility kernels, continuously audited via `objdump -d` in GitHub Actions.

## Included Kernels (`src/deterministic_primitives.cpp`)
- `hs_sat_add_u64` / `hs_sat_sub_u64` — Branchless saturating 64-bit integer arithmetic.
- `hs_clamp_i64` / `hs_abs_i64` — Branchless signed clamping and absolute value.
- `hs_midpoint_u64` — Overflow-safe shift-only integer midpoint.
- `hs_q16_mul` — Rounding fixed-point Q16.16 multiply (zero floating-point).
- `hs_popcount_u64` — SWAR 64-bit bit count.
- `hs_monotonic_window_ok` — Monotonic sequence-window admission predicate.

## Build & ISA Audit
```bash
g++ -O3 -std=c++17 -mno-sse -mno-avx -shared -fPIC src/deterministic_primitives.cpp -o /tmp/kernel.so
objdump -d /tmp/kernel.so | grep -E '\b(div|idiv|divq|idivq|divl|idivl|xmm|ymm|zmm)\b'
```

## License
MIT License — Copyright (c) 2026 Holodratic (holodratic.com).
