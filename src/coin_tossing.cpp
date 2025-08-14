#include "coin_tossing.hpp"
#include <chrono>
#include <algorithm>
#include <numeric>

namespace prime_match {

CoinTossing::CoinTossing() 
    : rng_(std::chrono::steady_clock::now().time_since_epoch().count()) {}

std::vector<uint8_t> CoinTossing::execute_coin_toss(int party_id, size_t seed_length) {
    // Simplified coin-tossing protocol simulation
    // In real implementation, this would involve network communication
    
    std::vector<uint8_t> commitment0 = simulate_party0_commit();
    std::vector<uint8_t> reveal1 = simulate_party1_reveal();
    
    return combine_commitments(commitment0, reveal1);
}

FieldVector CoinTossing::generate_random_fields(const std::vector<uint8_t>& seed, size_t count) {
    // Use seed to initialize deterministic random number generator
    std::seed_seq seq(seed.begin(), seed.end());
    std::mt19937_64 seeded_rng(seq);
    std::uniform_int_distribution<FieldElement> dist(0, FIELD_MODULUS - 1);
    
    FieldVector random_fields;
    random_fields.reserve(count);
    
    for (size_t i = 0; i < count; ++i) {
        random_fields.push_back(dist(seeded_rng));
    }
    
    return random_fields;
}

std::vector<size_t> CoinTossing::generate_permutation(const std::vector<uint8_t>& seed, size_t n) {
    // Create identity permutation
    std::vector<size_t> permutation(n);
    std::iota(permutation.begin(), permutation.end(), 0);
    
    // Use seed to shuffle
    std::seed_seq seq(seed.begin(), seed.end());
    std::mt19937_64 seeded_rng(seq);
    std::shuffle(permutation.begin(), permutation.end(), seeded_rng);
    
    return permutation;
}

std::vector<uint8_t> CoinTossing::simulate_party0_commit() {
    // Simulate Party 0's commitment
    std::vector<uint8_t> commitment(SECURITY_PARAMETER / 8);
    for (auto& byte : commitment) {
        byte = static_cast<uint8_t>(rng_());
    }
    return commitment;
}

std::vector<uint8_t> CoinTossing::simulate_party1_reveal() {
    // Simulate Party 1's random value reveal
    std::vector<uint8_t> reveal(SECURITY_PARAMETER / 8);
    for (auto& byte : reveal) {
        byte = static_cast<uint8_t>(rng_());
    }
    return reveal;
}

std::vector<uint8_t> CoinTossing::combine_commitments(const std::vector<uint8_t>& commit0, 
                                                    const std::vector<uint8_t>& commit1) {
    // XOR the two commitments to get shared randomness
    std::vector<uint8_t> combined(commit0.size());
    for (size_t i = 0; i < commit0.size(); ++i) {
        combined[i] = commit0[i] ^ commit1[i];
    }
    return combined;
}

} // namespace prime_match