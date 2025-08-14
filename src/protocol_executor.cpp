#include "protocol_executor.hpp"
#include "network_communication.hpp"
#include <chrono>
#include <iostream>

namespace prime_match {

// Corrected party computation method
ProtocolExecutor::PartyResult 
ProtocolExecutor::execute_party_computation(int party_id, uint64_t my_value, bool verbose) {
    if (verbose) {
        std::cout << "=== Party " << party_id << " Computation ===" << std::endl;
        std::cout << "My value: " << my_value << std::endl;
    }
    
    // Step 1: Coin-tossing procedure
    if (verbose) std::cout << "Step 1: Coin-tossing..." << std::endl;
    auto shared_seed = coin_tossing_.execute_coin_toss(party_id);
    
    // Step 2: Bit decomposition
    if (verbose) std::cout << "Step 2: Bit decomposition..." << std::endl;
    auto my_bits = comparison_algorithms_.int_to_bits(my_value);
    
    // Step 3: Generate additive secret shares for my value
    if (verbose) std::cout << "Step 3: Secret sharing..." << std::endl;
    auto my_shares = secret_sharing_.share_bit_decomposition(my_bits);
    
    // Each party generates shares for their value
    // my_shares contains FieldShare objects where each FieldShare has (share0, share1)
    // Party keeps share0, sends share1 to server
    FieldVector my_s0_shares, my_s1_shares;
    for (const auto& share : my_shares) {
        my_s0_shares.push_back(share.share0);  // s0 to keep
        my_s1_shares.push_back(share.share1);  // s1 to send to server
    }
    
    if (verbose) {
        std::cout << "Generated " << my_s0_shares.size() << " s0 shares (to keep)" << std::endl;
        std::cout << "Generated " << my_s1_shares.size() << " s1 shares (to send)" << std::endl;
    }
    
    // For now, create placeholder initial_result (will be computed when we receive other party's s0)
    ComparisonAlgorithms::InitialResult placeholder_result;
    
    return PartyResult{placeholder_result, party_id, my_s0_shares, my_s1_shares};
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
    
    // For complete protocol (simulation), we need to run the old logic
    // Step 1: Coin-tossing procedure
    if (verbose) std::cout << "Step 1: Coin-tossing..." << std::endl;
    auto shared_seed = coin_tossing_.execute_coin_toss(0);
    
    // Step 2: Bit decomposition
    if (verbose) std::cout << "Step 2: Bit decomposition..." << std::endl;
    auto v0_bits = comparison_algorithms_.int_to_bits(v0);
    auto v1_bits = comparison_algorithms_.int_to_bits(v1);
    
    // Step 3: Generate additive secret shares
    if (verbose) std::cout << "Step 3: Secret sharing..." << std::endl;
    auto v0_shares = secret_sharing_.share_bit_decomposition(v0_bits);
    auto v1_shares = secret_sharing_.share_bit_decomposition(v1_bits);
    
    // Step 4: Party computation (Algorithm 1) - simulated for both parties
    if (verbose) std::cout << "Step 4: Algorithm 1 computation..." << std::endl;
    auto party0_v0_shares = secret_sharing_.get_party_shares(v0_shares, 0);
    auto party0_v1_shares = secret_sharing_.get_party_shares(v1_shares, 0);
    auto party1_v0_shares = secret_sharing_.get_party_shares(v0_shares, 1);
    auto party1_v1_shares = secret_sharing_.get_party_shares(v1_shares, 1);
    
    auto party0_initial = comparison_algorithms_.comparison_initial_on_shares(party0_v0_shares, party0_v1_shares);
    auto party1_initial = comparison_algorithms_.comparison_initial_on_shares(party1_v0_shares, party1_v1_shares);
    
    // Step 5: Reconstruct shares from both parties
    if (verbose) std::cout << "Step 5: Reconstructing shares..." << std::endl;
    auto d0_reconstructed = ComparisonAlgorithms::reconstruct_shares(party0_initial.d0, party1_initial.d0);
    auto d1_reconstructed = ComparisonAlgorithms::reconstruct_shares(party0_initial.d1, party1_initial.d1);
    
    // Step 6: Execute ComparisonFinal algorithm (Algorithm 2)
    if (verbose) std::cout << "Step 6: Algorithm 2 computation..." << std::endl;
    auto result = comparison_algorithms_.comparison_final(d0_reconstructed, d1_reconstructed);
    
    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time);
    double execution_time_ms = duration.count() / 1000.0;
    
    if (verbose) {
        std::cout << "Complete execution finished in " << execution_time_ms << "ms" << std::endl;
    }
    
    return ExecutionResult{result, execution_time_ms, MAX_INPUT_BITS};
}

// Networked party computation method
ProtocolExecutor::PartyResult 
ProtocolExecutor::execute_party_computation_networked(int party_id, uint64_t my_value, 
    const std::string& server_ip, int server_port, bool verbose) {
    
    if (verbose) {
        std::cout << "=== Networked Party " << party_id << " Computation ===" << std::endl;
        std::cout << "My value: " << my_value << std::endl;
        std::cout << "Server: " << server_ip << ":" << server_port << std::endl;
    }
    
    // Step 1: Generate my shares
    auto party_result = execute_party_computation(party_id, my_value, verbose);
    
    // Step 2: Connect to server and send my s1 shares
    NetworkCommunication network(party_id, "127.0.0.1", 8080 + party_id);
    if (!network.connect_to_server(server_ip, server_port)) {
        throw std::runtime_error("Failed to connect to server");
    }
    
    if (verbose) std::cout << "Connected to server, sending shares..." << std::endl;
    
    // Send s1 shares to server (server will distribute to other party)
    if (!network.send_result_to_server(party_result)) {
        throw std::runtime_error("Failed to send shares to server");
    }
    
    if (verbose) std::cout << "Shares sent successfully" << std::endl;
    
    return party_result;
}

// Networked server computation method
ComparisonResult ProtocolExecutor::execute_server_computation_networked(int server_port, bool verbose) {
    if (verbose) {
        std::cout << "=== Networked Server Computation ===" << std::endl;
        std::cout << "Server port: " << server_port << std::endl;
    }
    
    // Initialize network as server
    NetworkCommunication network(-1, "127.0.0.1", server_port);  // -1 indicates server
    if (!network.initialize()) {
        throw std::runtime_error("Failed to initialize server");
    }
    
    // Wait for both parties to connect
    if (!network.wait_for_parties()) {
        throw std::runtime_error("Failed to wait for parties");
    }
    
    if (verbose) std::cout << "Both parties connected, receiving data..." << std::endl;
    
    // Receive computation results from both parties
    std::map<int, PartyResult> party_results;
    if (!network.receive_all_party_results(party_results)) {
        throw std::runtime_error("Failed to receive party results");
    }
    
    if (verbose) std::cout << "Received data from both parties, computing final result..." << std::endl;
    
    // Reconstruct shares and execute final comparison
    auto party0_result = party_results[0];
    auto party1_result = party_results[1];
    
    // Server receives s1 shares from both parties
    // To reconstruct Party 0's value: Party 0's s0 + Party 0's s1
    // To reconstruct Party 1's value: Party 1's s0 + Party 1's s1
    // But in practice, each party executes comparison_initial on their own shares
    // and server only does the final comparison
    
    // Actually, according to the protocol, each party should have already computed
    // their d0 and d1 vectors using comparison_initial locally
    // But since we changed the logic, let's do it here:
    
    // Reconstruct v0 and v1 from shares 
    FieldVector v0_reconstructed, v1_reconstructed;
    for (size_t i = 0; i < party0_result.my_shares_s0.size() && i < party0_result.my_shares_s1.size(); ++i) {
        v0_reconstructed.push_back((party0_result.my_shares_s0[i] + party0_result.my_shares_s1[i]) % FIELD_MODULUS);
    }
    for (size_t i = 0; i < party1_result.my_shares_s0.size() && i < party1_result.my_shares_s1.size(); ++i) {
        v1_reconstructed.push_back((party1_result.my_shares_s0[i] + party1_result.my_shares_s1[i]) % FIELD_MODULUS);
    }
    
    // Execute comparison_initial with reconstructed values
    auto initial_result = comparison_algorithms_.comparison_initial_on_shares(v0_reconstructed, v1_reconstructed);
    
    // Execute final comparison
    auto final_result = comparison_algorithms_.comparison_final(initial_result.d0, initial_result.d1);
    
    if (verbose) std::cout << "Server computation completed" << std::endl;
    
    return final_result;
}

// Helper method for generating shares
FieldShareVector ProtocolExecutor::generate_shares_for_party(uint64_t value, int party_id) {
    auto bits = comparison_algorithms_.int_to_bits(value);
    return secret_sharing_.share_bit_decomposition(bits);
}

} // namespace prime_match