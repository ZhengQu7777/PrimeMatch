#pragma once

#include <vector>
#include <cstdint>
#include <cstddef>

namespace prime_match {

// Field element type for Fq operations (8-bit as per paper)
using FieldElement = uint8_t;
using BitVector = std::vector<bool>;
using FieldVector = std::vector<FieldElement>;

// Security parameters
constexpr size_t SECURITY_PARAMETER = 128;
constexpr size_t FIELD_SIZE_BITS = 8;
constexpr FieldElement FIELD_MODULUS = 251; // Prime field (largest 8-bit prime)

// Protocol parameters
constexpr size_t MAX_INPUT_BITS = 8;  // Maximum input size in bits (8-bit as per paper)

struct ComparisonResult {
    bool b0; // v0 <= v1
    bool b1; // v1 <= v0
};

// Secret share structure for additive sharing
template<typename T>
struct AdditiveShare {
    T share0;
    T share1;
    
    AdditiveShare() = default;
    AdditiveShare(T s0, T s1) : share0(s0), share1(s1) {}
};

using FieldShare = AdditiveShare<FieldElement>;
using FieldShareVector = std::vector<FieldShare>;

} // namespace prime_match