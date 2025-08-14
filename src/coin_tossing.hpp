#pragma once

#include "common_types.hpp"
#include <random>
#include <vector>

namespace prime_match {

class CoinTossing {
public:
    CoinTossing();
    ~CoinTossing() = default;

    // Execute coin-tossing protocol between two parties
    // Returns shared random seed for pseudorandom generator
    std::vector<uint8_t> execute_coin_toss(int party_id, size_t seed_length = SECURITY_PARAMETER / 8);
    
    // Generate pseudorandom field elements from shared seed
    FieldVector generate_random_fields(const std::vector<uint8_t>& seed, size_t count);
    
    // Generate random permutation from shared seed
    std::vector<size_t> generate_permutation(const std::vector<uint8_t>& seed, size_t n);

private:
    std::mt19937_64 rng_;
    
    // Simulate network communication for coin toss
    std::vector<uint8_t> simulate_party0_commit();
    std::vector<uint8_t> simulate_party1_reveal();
    std::vector<uint8_t> combine_commitments(const std::vector<uint8_t>& commit0, 
                                          const std::vector<uint8_t>& commit1);
};

} // namespace prime_match