#include "protocol_executor.hpp"
#include <chrono>
#include <iostream>

namespace prime_match {

// New unified party computation method
ProtocolExecutor::PartyResult 
ProtocolExecutor::execute_party_computation(int party_id, uint64_t my_value, uint64_t other_value, bool verbose) {
    if (verbose) {
        std::cout << "=== Party " << party_id << " Computation ===" << std::endl;
        std::cout << "My value: " << my_value << ", Other value: " << other_value << std::endl;
    }
    
    // Step 1: Coin-tossing procedure
    if (verbose) std::cout << "Step 1: Coin-tossing..." << std::endl;
    auto shared_seed = coin_tossing_.execute_coin_toss(party_id);
    
    // Step 2: Bit decomposition
    if (verbose) std::cout << "Step 2: Bit decomposition..." << std::endl;
    auto my_bits = comparison_algorithms_.int_to_bits(my_value);
    auto other_bits = comparison_algorithms_.int_to_bits(other_value);
    
    // Step 3: Generate additive secret shares
    if (verbose) std::cout << "Step 3: Secret sharing..." << std::endl;
    auto my_shares = secret_sharing_.share_bit_decomposition(my_bits);
    auto other_shares = secret_sharing_.share_bit_decomposition(other_bits);
    
    // Step 4: Party computation (Algorithm 1)
    if (verbose) std::cout << "Step 4: Algorithm 1 computation..." << std::endl;
    auto my_v0_shares = secret_sharing_.get_party_shares(
        (party_id == 0) ? my_shares : other_shares, party_id);
    auto my_v1_shares = secret_sharing_.get_party_shares(
        (party_id == 0) ? other_shares : my_shares, party_id);
    
    auto initial_result = comparison_algorithms_.comparison_initial_on_shares(my_v0_shares, my_v1_shares);
    
    return PartyResult{initial_result, party_id};
}

// Server computation method (Algorithm 2 + reconstruction)
ComparisonResult 
ProtocolExecutor::execute_server_computation(
    const PartyResult& party0_result,
    const PartyResult& party1_result,
    bool verbose) {
    
    if (verbose) {
        std::cout << "=== Server Computation ===" << std::endl;
        std::cout << "Processing results from Party " << party0_result.party_id 
                  << " and Party " << party1_result.party_id << std::endl;
    }
    
    // Step 5: Reconstruct shares from both parties
    if (verbose) std::cout << "Step 5: Reconstructing shares..." << std::endl;
    auto d0_reconstructed = ComparisonAlgorithms::reconstruct_shares(
        party0_result.initial_result.d0, party1_result.initial_result.d0);
    auto d1_reconstructed = ComparisonAlgorithms::reconstruct_shares(
        party0_result.initial_result.d1, party1_result.initial_result.d1);
    
    // Step 6: Execute ComparisonFinal algorithm (Algorithm 2)
    if (verbose) std::cout << "Step 6: Algorithm 2 computation..." << std::endl;
    return comparison_algorithms_.comparison_final(d0_reconstructed, d1_reconstructed);
}

// Convenience method for complete protocol execution (for testing/demo)
ProtocolExecutor::ExecutionResult 
ProtocolExecutor::execute_complete_protocol(uint64_t v0, uint64_t v1, bool verbose) {
    auto start_time = std::chrono::high_resolution_clock::now();
    
    if (verbose) {
        std::cout << "=== Prime Match Protocol 4.2 Complete Execution ===" << std::endl;
        std::cout << "Inputs: v0=" << v0 << ", v1=" << v1 << std::endl;
    }
    
    // Execute party computations
    auto party0_result = execute_party_computation(0, v0, v1, verbose);
    auto party1_result = execute_party_computation(1, v1, v0, verbose);
    
    // Execute server computation
    auto result = execute_server_computation(party0_result, party1_result, verbose);
    
    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time);
    double execution_time_ms = duration.count() / 1000.0;
    
    if (verbose) {
        std::cout << "Complete execution finished in " << execution_time_ms << "ms" << std::endl;
    }
    
    return ExecutionResult{result, execution_time_ms, MAX_INPUT_BITS};
}

// Helper method for generating shares
FieldShareVector ProtocolExecutor::generate_shares_for_party(uint64_t value, int party_id) {
    auto bits = comparison_algorithms_.int_to_bits(value);
    return secret_sharing_.share_bit_decomposition(bits);
}

} // namespace prime_match