#pragma once

#include "common_types.hpp"
#include <random>
#include <vector>

namespace prime_match {

class SecretSharing {
public:
    SecretSharing();
    ~SecretSharing() = default;

    // Generate additive secret shares for a field element
    FieldShare share_field_element(FieldElement value);
    
    // Generate additive secret shares for bit decomposition
    FieldShareVector share_bit_decomposition(const BitVector& bits);
    
    // Reconstruct field element from shares
    FieldElement reconstruct_field_element(const FieldShare& shares);
    
    // Reconstruct bit vector from shares
    BitVector reconstruct_bit_vector(const FieldShareVector& shares);
    
    // Get share for party i (0 or 1)
    FieldElement get_party_share(const FieldShare& shares, int party_id);
    FieldVector get_party_shares(const FieldShareVector& shares, int party_id);

private:
    std::mt19937_64 rng_;
    std::uniform_int_distribution<FieldElement> field_dist_;
};

} // namespace prime_match