#include "secret_sharing.hpp"
#include <random>
#include <chrono>

namespace prime_match {

SecretSharing::SecretSharing() 
    : rng_(std::chrono::steady_clock::now().time_since_epoch().count()),
      field_dist_(0, FIELD_MODULUS - 1) {}

FieldShare SecretSharing::share_field_element(FieldElement value) {
    FieldElement share0 = field_dist_(rng_);
    FieldElement share1 = (value >= share0) ? (value - share0) : (value + FIELD_MODULUS - share0);
    return FieldShare(share0, share1);
}

FieldShareVector SecretSharing::share_bit_decomposition(const BitVector& bits) {
    FieldShareVector shares;
    shares.reserve(bits.size());
    
    for (bool bit : bits) {
        FieldElement bit_value = bit ? 1 : 0;
        shares.push_back(share_field_element(bit_value));
    }
    
    return shares;
}

FieldElement SecretSharing::reconstruct_field_element(const FieldShare& shares) {
    return (shares.share0 + shares.share1) % FIELD_MODULUS;
}

BitVector SecretSharing::reconstruct_bit_vector(const FieldShareVector& shares) {
    BitVector bits;
    bits.reserve(shares.size());
    
    for (const auto& share : shares) {
        FieldElement value = reconstruct_field_element(share);
        bits.push_back(value != 0);
    }
    
    return bits;
}

FieldElement SecretSharing::get_party_share(const FieldShare& shares, int party_id) {
    return (party_id == 0) ? shares.share0 : shares.share1;
}

FieldVector SecretSharing::get_party_shares(const FieldShareVector& shares, int party_id) {
    FieldVector party_shares;
    party_shares.reserve(shares.size());
    
    for (const auto& share : shares) {
        party_shares.push_back(get_party_share(share, party_id));
    }
    
    return party_shares;
}

// Field arithmetic operations moved to FieldArithmetic class

} // namespace prime_match