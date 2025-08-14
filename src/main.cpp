#include <iostream>
#include <iomanip>
#include <string>
#include <cstdlib>
#include "protocol_executor.hpp"
#include "performance_test.hpp"

using namespace prime_match;

void print_usage(const char* program_name) {
    std::cout << "Usage: " << program_name << " [options]\n";
    std::cout << "Options:\n";
    std::cout << "  --party <0|1|server>     Run as Party 0, Party 1, or Server\n";
    std::cout << "  --value <number>         Input value for the party\n";
    std::cout << "  --other-value <number>   Other party's value (for simulation)\n";
    std::cout << "  --port <port>            Port number for network communication\n";
    std::cout << "  --ip <address>           IP address for server (default: 127.0.0.1)\n";
    std::cout << "  --networked              Use network communication between parties\n";
    std::cout << "  --test                   Run built-in test suite\n";
    std::cout << "  --benchmark              Run performance benchmarks (reproduces paper results)\n";
    std::cout << "  --perf-test <symbols>    Run performance test for specific symbol count\n";
    std::cout << "  --perf-quick             Run quick performance test (100, 200, 10000 symbols)\n";
    std::cout << "  --help                   Show this help message\n\n";
    std::cout << "Examples:\n";
    std::cout << "  # Run built-in tests\n";
    std::cout << "  " << program_name << " --test\n\n";
    std::cout << "  # Run performance benchmarks matching the paper\n";
    std::cout << "  " << program_name << " --benchmark\n\n";
    std::cout << "  # Run quick performance test for requested symbol counts\n";
    std::cout << "  " << program_name << " --perf-quick\n\n";
    std::cout << "  # Run performance test for specific symbol count\n";
    std::cout << "  " << program_name << " --perf-test 1000\n\n";
    std::cout << "  # Simulate three-party protocol (local simulation)\n";
    std::cout << "  " << program_name << " --party 0 --value 10 --other-value 20\n";
    std::cout << "  " << program_name << " --party 1 --value 20 --other-value 10\n";
    std::cout << "  " << program_name << " --party server\n\n";
    std::cout << "  # Real networked protocol (run on separate machines/terminals)\n";
    std::cout << "  # Terminal 1 (Server):\n";
    std::cout << "  " << program_name << " --party server --networked --port 8080\n";
    std::cout << "  # Terminal 2 (Party 0):\n";
    std::cout << "  " << program_name << " --party 0 --value 10 --networked --ip 127.0.0.1 --port 8080\n";
    std::cout << "  # Terminal 3 (Party 1):\n";
    std::cout << "  " << program_name << " --party 1 --value 20 --networked --ip 127.0.0.1 --port 8080\n";
}

void print_comparison_result(const ComparisonResult& result, uint64_t v0, uint64_t v1) {
    std::cout << "Comparison Result for v0=" << v0 << ", v1=" << v1 << ":\n";
    std::cout << "  b0 (v0 <= v1): " << std::boolalpha << result.b0 << "\n";
    std::cout << "  b1 (v1 <= v0): " << std::boolalpha << result.b1 << "\n";
    
    // Verify correctness
    bool expected_b0 = (v0 <= v1);
    bool expected_b1 = (v1 <= v0);
    
    std::cout << "  Expected b0: " << std::boolalpha << expected_b0 << "\n";
    std::cout << "  Expected b1: " << std::boolalpha << expected_b1 << "\n";
    
    bool correct = (result.b0 == expected_b0) && (result.b1 == expected_b1);
    std::cout << "  Result: " << (correct ? "✓ CORRECT" : "✗ INCORRECT") << "\n\n";
}

void run_basic_tests() {
    std::cout << "Prime Match Protocol 4.2 - Basic Tests\n";
    std::cout << "=====================================\n\n";
    
    ProtocolExecutor executor;
    
    std::vector<std::pair<uint64_t, uint64_t>> test_cases = {
        {10, 20}, {30, 15}, {25, 25}, {0, 100}, {255, 1}
    };
    
    for (const auto& test_case : test_cases) {
        uint64_t v0 = test_case.first;
        uint64_t v1 = test_case.second;
        
        auto execution_result = executor.execute_complete_protocol(v0, v1, true);
        
        std::cout << "Execution time: " << execution_result.execution_time_ms << "ms\n";
        std::cout << "Total shares: " << execution_result.total_shares << "\n";
        print_comparison_result(execution_result.result, v0, v1);
        std::cout << std::string(50, '-') << "\n";
    }
}

void simulate_party(int party_id, uint64_t my_value, uint64_t other_value, int port = 8080, const std::string& ip = "localhost") {
    std::cout << "Prime Match Protocol 4.2 - Party " << party_id << " Simulation\n";
    std::cout << "==========================================================\n";
    std::cout << "Configuration:\n";
    std::cout << "  Party ID: " << party_id << "\n";
    std::cout << "  My Value: " << my_value << "\n";
    std::cout << "  Other Value: " << other_value << " (for simulation)\n";
    std::cout << "  Port: " << port << "\n";
    std::cout << "  IP: " << ip << "\n\n";
    
    ProtocolExecutor executor;
    
    // Execute party computation only
    auto party_result = executor.execute_party_computation(party_id, my_value, true);
    
    std::cout << "\n=== Party Computation Complete ===\n";
    std::cout << "Party " << party_id << " has completed local computation.\n";
    std::cout << "Generated s0 shares (to keep) and s1 shares (to send).\n";
    std::cout << "Note: In real deployment, s1 shares would be sent to the server.\n";
    
    // For demonstration, also show what the complete protocol would yield
    std::cout << "\n=== Simulating Complete Protocol ===\n";
    auto complete_result = executor.execute_complete_protocol(my_value, other_value, false);
    
    uint64_t v0 = (party_id == 0) ? my_value : other_value;
    uint64_t v1 = (party_id == 0) ? other_value : my_value;
    
    print_comparison_result(complete_result.result, v0, v1);
}

void run_networked_party(int party_id, uint64_t my_value, const std::string& server_ip, int server_port) {
    std::cout << "Prime Match Protocol 4.2 - Networked Party " << party_id << "\n";
    std::cout << "============================================================\n";
    std::cout << "Configuration:\n";
    std::cout << "  Party ID: " << party_id << "\n";
    std::cout << "  My Value: " << my_value << "\n";
    std::cout << "  Server: " << server_ip << ":" << server_port << "\n\n";
    
    ProtocolExecutor executor;
    
    try {
        auto party_result = executor.execute_party_computation_networked(party_id, my_value, server_ip, server_port, true);
        std::cout << "\n=== Networked Party Computation Complete ===\n";
        std::cout << "Party " << party_id << " has completed networked computation and sent shares to server.\n";
        std::cout << "Waiting for server to compute final result and broadcast to all parties.\n";
        
    } catch (const std::exception& e) {
        std::cerr << "Error in networked party computation: " << e.what() << std::endl;
    }
}

void simulate_server(int port = 8080) {
    std::cout << "Prime Match Protocol 4.2 - Server Simulation\n";
    std::cout << "===========================================\n";
    std::cout << "Configuration:\n";
    std::cout << "  Role: Server (P*)\n";
    std::cout << "  Port: " << port << "\n\n";
    
    std::cout << "Server ready to receive shares from parties...\n";
    std::cout << "[In real implementation: wait for network connections]\n";
    std::cout << "Server would:\n";
    std::cout << "1. Receive shares from Party 0\n";
    std::cout << "2. Receive shares from Party 1\n";
    std::cout << "3. Reconstruct field elements\n";
    std::cout << "4. Execute ComparisonFinal algorithm\n";
    std::cout << "5. Return result to both parties\n";
}

void run_networked_server(int port) {
    std::cout << "Prime Match Protocol 4.2 - Networked Server\n";
    std::cout << "==========================================\n";
    std::cout << "Configuration:\n";
    std::cout << "  Role: Server (P*)\n";
    std::cout << "  Port: " << port << "\n\n";
    
    ProtocolExecutor executor;
    
    try {
        auto result = executor.execute_server_computation_networked(port, true);
        
        std::cout << "\n=== Final Protocol Result ===\n";
        std::cout << "b0 (v0 <= v1): " << std::boolalpha << result.b0 << "\n";
        std::cout << "b1 (v1 <= v0): " << std::boolalpha << result.b1 << "\n";
        std::cout << "\nServer computation completed successfully.\n";
        
    } catch (const std::exception& e) {
        std::cerr << "Error in networked server computation: " << e.what() << std::endl;
    }
}

void run_performance_benchmarks() {
    PerformanceTest perf_test;
    perf_test.run_performance_test();
}

void run_quick_performance_test() {
    PerformanceTest perf_test;
    perf_test.run_performance_test({100, 200, 10000});
}

void run_specific_performance_test(int num_symbols) {
    PerformanceTest perf_test;
    perf_test.run_performance_test({num_symbols});
}

int main(int argc, char* argv[]) {
    if (argc == 1) {
        print_usage(argv[0]);
        return 0;
    }
    
    // Parse command line arguments
    std::string party_type;
    uint64_t value = 0;
    uint64_t other_value = 0;
    int port = 8080;
    std::string ip = "127.0.0.1";
    bool run_tests = false;
    bool run_benchmarks = false;
    bool run_quick_perf = false;
    bool networked_mode = false;
    int perf_test_symbols = 0;
    
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        
        if (arg == "--help") {
            print_usage(argv[0]);
            return 0;
        } else if (arg == "--test") {
            run_tests = true;
        } else if (arg == "--benchmark") {
            run_benchmarks = true;
        } else if (arg == "--perf-quick") {
            run_quick_perf = true;
        } else if (arg == "--perf-test" && i + 1 < argc) {
            perf_test_symbols = std::stoi(argv[++i]);
        } else if (arg == "--networked") {
            networked_mode = true;
        } else if (arg == "--party" && i + 1 < argc) {
            party_type = argv[++i];
        } else if (arg == "--value" && i + 1 < argc) {
            value = std::stoull(argv[++i]);
        } else if (arg == "--other-value" && i + 1 < argc) {
            other_value = std::stoull(argv[++i]);
        } else if (arg == "--port" && i + 1 < argc) {
            port = std::stoi(argv[++i]);
        } else if (arg == "--ip" && i + 1 < argc) {
            ip = argv[++i];
        }
    }
    
    try {
        if (run_tests) {
            run_basic_tests();
        } else if (run_benchmarks) {
            run_performance_benchmarks();
        } else if (run_quick_perf) {
            run_quick_performance_test();
        } else if (perf_test_symbols > 0) {
            run_specific_performance_test(perf_test_symbols);
        } else if (party_type == "0") {
            if (networked_mode) {
                run_networked_party(0, value, ip, port);
            } else {
                simulate_party(0, value, other_value, port, ip);
            }
        } else if (party_type == "1") {
            if (networked_mode) {
                run_networked_party(1, value, ip, port);
            } else {
                simulate_party(1, value, other_value, port, ip);
            }
        } else if (party_type == "server") {
            if (networked_mode) {
                run_networked_server(port);
            } else {
                simulate_server(port);
            }
        } else {
            std::cout << "Error: Invalid or missing option. Use --help for usage.\n";
            return 1;
        }
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}