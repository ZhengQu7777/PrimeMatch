#pragma once

#include <vector>
#include <cstdint>


using FieldElement = uint64_t;
using BitVector = std::vector<bool>;
using FieldVector = std::vector<FieldElement>;

constexpr int SECURITY_PARAMETER = 128;
constexpr int FIELD_SIZE_BITS = 8;
constexpr uint64_t FIELD_MODULUS = 1ULL << 34;

constexpr int VECTOR_SIZE_BITS = 32;
constexpr uint64_t SEED = 123456789;

struct AdditiveShares {
    FieldVector s0;
    FieldVector s1;
};

struct InitialResult {
    FieldVector d0;
    FieldVector d1;
};

struct FinalResult {
    bool b0;
    bool b1;
};

struct TimingStats {
    double socket_setup_ms = 0.0;
    double computation_ms = 0.0;
    double communication_ms = 0.0;
    double total_ms = 0.0;
};