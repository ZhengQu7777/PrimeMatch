#include "comparison_algorithms.hpp"
#include <algorithm>
#include <numeric>
#include <random>

namespace prime_match {

ComparisonAlgorithms::ComparisonAlgorithms() 
    : coin_tossing_() {}

ComparisonAlgorithms::InitialResult 
ComparisonAlgorithms::comparison_initial_on_shares(const FieldVector& v0_shares, const FieldVector& v1_shares) {
    size_t n = v0_shares.size();
    
    FieldVector c0(n + 1), c1(n + 1);
    FieldElement w_accum = 0;
    
    for (size_t j = 0; j < n; ++j) {
        FieldElement v0_j = v0_shares[j];  // This is a share, not plaintext
        FieldElement v1_j = v1_shares[j];  // This is a share, not plaintext
        
        // Step 3: Set c0_j := 1 + v0_j - v1_j + w_accum
        c0[j] = (1 + v0_j - v1_j + w_accum) % FIELD_MODULUS;
        
        // Step 4: Set c1_j := -1 + v0_j - v1_j + w_accum  
        c1[j] = (FIELD_MODULUS - 1 + v0_j - v1_j + w_accum) % FIELD_MODULUS;
        
        // Step 5: Set w_j := (v0_j - v1_j) and w_accum += 2^(2+j) * w_j
        FieldElement w_j = (v0_j - v1_j) % FIELD_MODULUS;
        FieldElement power_factor = (1 << (2 + j)) % FIELD_MODULUS; // 2^(2+j) mod p
        w_accum = (w_accum + power_factor * w_j) % FIELD_MODULUS;
    }
    
    // Step 6: Set c0_n and c1_n equal to w_accum
    c0[n] = w_accum;
    c1[n] = w_accum;
    
    // Step 7-11: Sample random permutation and re-randomize
    // Create a seed for deterministic permutation generation
    std::vector<uint8_t> seed(SECURITY_PARAMETER / 8);
    std::random_device rd;
    std::mt19937 rng(rd());
    for (auto& byte : seed) {
        byte = static_cast<uint8_t>(rng());
    }
    auto permutation = coin_tossing_.generate_permutation(seed, n + 1);
    
    FieldVector d0(n + 1), d1(n + 1);
    std::uniform_int_distribution<FieldElement> dist(1, FIELD_MODULUS - 1);
    
    for (size_t j = 0; j <= n; ++j) {
        FieldElement s0_j = dist(rng);
        FieldElement s1_j = dist(rng);
        
        d0[j] = (s0_j * c0[permutation[j]]) % FIELD_MODULUS;
        d1[j] = (s1_j * c1[permutation[j]]) % FIELD_MODULUS;
    }
    
    return InitialResult{d0, d1};
}

// comparison_initial method removed - only use comparison_initial_on_shares

// Implementation of Algorithm 2: ComparisonFinal
ComparisonResult 
ComparisonAlgorithms::comparison_final(const FieldVector& d0, const FieldVector& d1) {
    // Step 1: Assign b0 := any(d0_j == 0 for j in 0..n)
    bool b0 = false;
    for (FieldElement val : d0) {
        if (val == 0) {
            b0 = true;
            break;
        }
    }
    
    // Step 2: Assign b1 := any(d1_j == 0 for j in 0..n)  
    bool b1 = false;
    for (FieldElement val : d1) {
        if (val == 0) {
            b1 = true;
            break;
        }
    }
    
    return ComparisonResult{b0, b1};
}

BitVector ComparisonAlgorithms::int_to_bits(uint64_t value, size_t bit_length) {
    BitVector bits(bit_length);
    
    for (size_t i = 0; i < bit_length; ++i) {
        // Big-endian bit decomposition (MSB first)
        bits[i] = (value >> (bit_length - 1 - i)) & 1;
    }
    
    return bits;
}

uint64_t ComparisonAlgorithms::bits_to_int(const BitVector& bits) {
    uint64_t value = 0;
    
    for (size_t i = 0; i < bits.size(); ++i) {
        if (bits[i]) {
            value |= (1ULL << (bits.size() - 1 - i));
        }
    }
    
    return value;
}

// Field arithmetic operations moved to FieldArithmetic class


// random_non_zero_field moved to FieldArithmetic class

// Protocol execution moved to ProtocolExecutor class

// Static utility functions for share reconstruction
FieldElement ComparisonAlgorithms::reconstruct_field_element(const FieldShare& share) {
    return (share.share0 + share.share1) % FIELD_MODULUS;
}

FieldVector ComparisonAlgorithms::reconstruct_shares(const FieldVector& shares0, const FieldVector& shares1) {
    FieldVector reconstructed;
    reconstructed.reserve(shares0.size());
    
    for (size_t i = 0; i < shares0.size(); ++i) {
        FieldShare share{shares0[i], shares1[i]};
        reconstructed.push_back(reconstruct_field_element(share));
    }
    
    return reconstructed;
}

} // namespace prime_match