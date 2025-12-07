#pragma once

#include <vector>
#include <cstdint> // support uint64_t
#include <cstddef> 

using FieldElement = uint64_t;
using BitVector = std::vector<bool>;
using FieldVector = std::vector<FieldElement>;

constexpr int SECURITY_PARAMETER = 128;
constexpr uint64_t FIELD_MODULUS = 1ULL << 34;
constexpr int VECTOR_SIZE_BITS = 32;

constexpr uint64_t SEED = 123456789;

struct InitialResult {
    FieldVector d0;
    FieldVector d1;
};

struct FinalResult {
    uint8_t b0;
    uint8_t b1;
};

struct BooleanShares {
    uint32_t s0;
    uint32_t s1;
};

struct AdditiveShares {
    FieldVector s0;
    FieldVector s1;
};

struct TimingStats {
    double socket_setup_ms = 0.0;
    double computation_ms = 0.0;
    double communication_ms = 0.0;
    double total_ms = 0.0;
};