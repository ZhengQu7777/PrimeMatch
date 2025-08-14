#pragma once

#include "common_types.hpp"
#include "coin_tossing.hpp"
#include <vector>
#include <cstddef>

namespace prime_match {

// Core comparison algorithms (Algorithm 1 and 2 from the paper)
class ComparisonAlgorithms {
public:
    ComparisonAlgorithms();
    ~ComparisonAlgorithms() = default;

    struct InitialResult {
        FieldVector d0;
        FieldVector d1;
    };
    
    // Algorithm 1: ComparisonInitial - operates on field shares (Protocol 4.2)
    InitialResult comparison_initial_on_shares(const FieldVector& v0_shares, const FieldVector& v1_shares);
    
    ComparisonResult comparison_final(const FieldVector& d0, const FieldVector& d1);
    
    BitVector int_to_bits(uint64_t value, size_t bit_length = MAX_INPUT_BITS);
    
    uint64_t bits_to_int(const BitVector& bits);
    
    // Utility functions for share reconstruction
    static FieldElement reconstruct_field_element(const FieldShare& share);
    static FieldVector reconstruct_shares(const FieldVector& shares0, const FieldVector& shares1);

private:
    CoinTossing coin_tossing_;
};

} // namespace prime_match