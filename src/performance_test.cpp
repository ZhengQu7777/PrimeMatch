#include "performance_test.hpp"

namespace prime_match {

// PerfResults implementation
void PerfResults::print() const {
    std::cout << std::fixed << std::setprecision(3);
    std::cout << "Symbols: " << std::setw(6) << num_symbols
              << " | Latency: " << std::setw(8) << latency_ms << "ms"
              << " | Throughput: " << std::setw(8) << throughput_tps << " tps" << std::endl;
}

// PerformanceTest implementation
PerformanceTest::PerformanceTest() : rng_(std::random_device{}()) {}

void PerformanceTest::run_performance_test(const std::vector<int>& symbol_counts, int num_runs) {
    std::cout << "\n=== Prime Match Performance Test ===" << std::endl;
    std::cout << "Client-to-Client Protocol Performance\n" << std::endl;
    
    for (int symbols : symbol_counts) {
        auto result = test_client_to_client(symbols, num_runs);
        result.print();
    }
}

PerfResults PerformanceTest::test_client_to_client(int num_symbols, int num_runs) {
    std::vector<double> run_times;
    run_times.reserve(num_runs);
    
    std::cout << "Testing " << num_symbols << " symbols (" << num_runs << " runs)..." << std::flush;
    
    for (int run = 0; run < num_runs; ++run) {
        auto start_time = std::chrono::high_resolution_clock::now();
        
        // Generate test data
        auto client1_orders = generate_random_values(num_symbols);
        auto client2_orders = generate_random_values(num_symbols);
        
        // Execute protocol for each symbol
        for (int i = 0; i < num_symbols; ++i) {
            auto party0_result = protocol_executor_.execute_party_computation(0, client1_orders[i], client2_orders[i]);
            auto party1_result = protocol_executor_.execute_party_computation(1, client2_orders[i], client1_orders[i]);
            protocol_executor_.execute_server_computation(party0_result, party1_result);
        }
        
        auto end_time = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time);
        run_times.push_back(duration.count() / 1000.0);
        
        std::cout << "." << std::flush;
    }
    
    // Calculate statistics
    double avg_time = 0.0;
    for (double time : run_times) {
        avg_time += time;
    }
    avg_time /= num_runs;
    
    double throughput = (num_symbols * 1000.0) / avg_time; // symbols per second
    
    std::cout << " Done!" << std::endl;
    
    return PerfResults{num_symbols, avg_time, throughput};
}

std::vector<uint64_t> PerformanceTest::generate_random_values(int count, uint64_t max_value) {
    std::vector<uint64_t> values(count);
    std::uniform_int_distribution<uint64_t> dist(1, max_value);
    
    for (int i = 0; i < count; ++i) {
        values[i] = dist(rng_);
    }
    
    return values;
}

} // namespace prime_match