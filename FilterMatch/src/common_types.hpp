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
constexpr int NUM_INTEREST = 100;
constexpr uint64_t SEED = 123456789;

// naming conventions:

// BooleanShares -> bool_shares : {uint32_t:s0, uint32_t:s1}.    
// AdditiveShares -> add_shares : {FieldVector:s0, FieldVector:s1}.
// a bool_shares is a two-member struct, a bool_share is a uint32_t value.

// vector<BooleanShares> -> bool_shares_vector : [ (uint32_t:s0, uint32_t:s1), (uint32_t:s0, uint32_t:s1), ... ].
// vector<AdditiveShares> -> add_shares_vector : [ (FieldVector:s0, FieldVector:s1), (FieldVector:s0, FieldVector:s1), ... ].

// vector<FieldVector> -> field_vector_vector 
// vector<FieldVector:bool_share> -> bool_share_vector
// vector<FieldVector:add_share> -> add_share_vector
// vector<FieldVector:comparison_initial_result> -> comparison_initial_result_vector

// vector<uint32_t> -> value_vector 
// vector<uint32_t:equality_initial_result> -> equality_initial_result_vector.
// vector<uint8_t> -> bool_vector 
// vector<uint8_t:equality_final_result> -> equality_final_result_vector 
// vector<uint8_t:comparison_final_result> -> comparison_final_result_vector.

// For simp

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