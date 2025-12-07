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

// naming conventions:

// BooleanShares -> bool_shares : {uint32_t:s0, uint32_t:s1}.    
// AdditiveShares -> add_shares : {FieldVector:s0, FieldVector:s1}.
// a bool_shares contains two uint32_t, a bool_share is a uint32_t value.
// a add_shares contains two FieldVector, an add_share is a FieldVector.

// vector<uint32_t> (num_symbols) -> value_vector 

// vector<BooleanShares> (num_symbols) -> bool_shares_vector : [ (uint32_t:s0, uint32_t:s1), (uint32_t:s0, uint32_t:s1), ... ].
// vector<AdditiveShares> (num_symbols) -> add_shares_vector : [ (FieldVector:s0, FieldVector:s1), (FieldVector:s0, FieldVector:s1), ... ].

// vector<uint32_t:bool_share> (num_symbols) -> bool_share_vector
// vector<FieldVector(32):add_share> (num_symbols) -> add_share_vector
// vector<FieldVector(33):comparison_initial_result> (num_symbols) -> comparison_initial_result_vector
// vector<uint32_t:equality_initial_result> (num_symbols) -> equality_initial_result_vector.


// vector<uint8_t:equality_final_result> (num_symbols) -> equality_final_result_vector 
// vector<uint8_t:comparison_final_result> (num_symbols) -> comparison_final_result_vector.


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