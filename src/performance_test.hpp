#pragma once

#include <chrono>
#include <vector>
#include <string>
#include <iostream>
#include <iomanip>
#include <random>
#include "protocol_executor.hpp"

namespace prime_match {

// Simple performance test results
struct PerfResults {
    int num_symbols;
    double latency_ms;
    double throughput_tps;
    
    void print() const;
};

// Simplified performance test class
class PerformanceTest {
public:
    PerformanceTest();
    
    // Single performance test method with configurable parameters
    void run_performance_test(const std::vector<int>& symbol_counts = {100, 200, 500, 1000, 2000, 4000, 10000}, int num_runs = 5);
    
private:
    ProtocolExecutor protocol_executor_;
    std::mt19937 rng_;
    
    std::vector<uint64_t> generate_random_values(int count, uint64_t max_value = 10000);
    PerfResults test_client_to_client(int num_symbols, int num_runs);
};

} // namespace prime_match