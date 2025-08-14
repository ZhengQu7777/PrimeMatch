#pragma once

#include "common_types.hpp"
#include "secret_sharing.hpp"
#include "coin_tossing.hpp"
#include "comparison_algorithms.hpp"

namespace prime_match {

// Unified protocol execution engine
class ProtocolExecutor {
public:
    ProtocolExecutor() = default;
    ~ProtocolExecutor() = default;
    
    // Party computation result (output from Algorithm 1)
    struct PartyResult {
        ComparisonAlgorithms::InitialResult initial_result;
        int party_id;
    };
    
    // Complete protocol execution result with metrics
    struct ExecutionResult {
        ComparisonResult result;
        double execution_time_ms;
        size_t total_shares;
    };
    
    // Execute party computation (Party 0 or Party 1 - same logic)
    PartyResult execute_party_computation(int party_id, uint64_t my_value, uint64_t other_value, bool verbose = false);
    
    // Execute server computation (Algorithm 2 + reconstruction)
    ComparisonResult execute_server_computation(
        const PartyResult& party0_result,
        const PartyResult& party1_result,
        bool verbose = false);
        
    // Convenience method: execute complete protocol for testing/demo
    ExecutionResult execute_complete_protocol(uint64_t v0, uint64_t v1, bool verbose = false);
    
private:
    SecretSharing secret_sharing_;
    CoinTossing coin_tossing_;
    ComparisonAlgorithms comparison_algorithms_;
    
    // Helper methods
    FieldShareVector generate_shares_for_party(uint64_t value, int party_id);
};

} // namespace prime_match