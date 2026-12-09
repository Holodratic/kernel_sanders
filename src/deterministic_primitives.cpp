// deterministic_primitives.cpp
// Pure 0-FP, 0-divq, 0-malloc C++17 bare-metal arithmetic & bitwise primitives.
// MIT License - Holodratic (holodratic.com). Zero external dependencies.

#include <cstdint>

extern "C" {

uint64_t hs_sat_add_u64(uint64_t a, uint64_t b) noexcept {
    uint64_t sum = a + b;
    uint64_t overflow = (sum < a) ? ~uint64_t(0) : uint64_t(0);
    return sum | overflow;
}

uint64_t hs_sat_sub_u64(uint64_t a, uint64_t b) noexcept {
    uint64_t diff = a - b;
    uint64_t mask = (a >= b) ? ~uint64_t(0) : uint64_t(0);
    return diff & mask;
}

int64_t hs_clamp_i64(int64_t x, int64_t lo, int64_t hi) noexcept {
    int64_t t = (x < lo) ? lo : x;
    return (t > hi) ? hi : t;
}

uint64_t hs_midpoint_u64(uint64_t a, uint64_t b) noexcept {
    return (a & b) + ((a ^ b) >> 1);
}

int32_t hs_q16_mul(int32_t a, int32_t b) noexcept {
    int64_t prod = static_cast<int64_t>(a) * static_cast<int64_t>(b);
    int64_t rounded = prod + (int64_t(1) << 15);
    return static_cast<int32_t>(rounded >> 16);
}

uint64_t hs_abs_i64(int64_t x) noexcept {
    uint64_t ux = static_cast<uint64_t>(x);
    uint64_t mask = static_cast<uint64_t>(x >> 63);
    return (ux ^ mask) - mask;
}

uint32_t hs_popcount_u64(uint64_t x) noexcept {
    x = x - ((x >> 1) & 0x5555555555555555ULL);
    x = (x & 0x3333333333333333ULL) + ((x >> 2) & 0x3333333333333333ULL);
    x = (x + (x >> 4)) & 0x0F0F0F0F0F0F0F0FULL;
    return static_cast<uint32_t>((x * 0x0101010101010101ULL) >> 56);
}

uint32_t hs_monotonic_window_ok(uint64_t prev_seq, uint64_t curr_seq, uint64_t max_step) noexcept {
    uint64_t delta = curr_seq - prev_seq;
    return (curr_seq > prev_seq && delta <= max_step) ? 1U : 0U;
}

} // extern "C"
