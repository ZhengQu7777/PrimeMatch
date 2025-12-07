#pragma once

#include <sys/socket.h> //support: socket(), bind(), listen()
#include <netinet/in.h> //support: sockaddr_in, htons()
#include <arpa/inet.h> //support: inet_pton()
#include <unistd.h> //support: close()

#include "comparison_algorithm.hpp"
#include "equality_algorithm.hpp"

class ProtocolExecutorParty{
public:

    ComparisonAlgorithm comparison_algorithm_;
    EqualityAlgorithm equality_algorithm_;

    int execute_client_computation(int num_symbols, std::vector<uint32_t> my_values, const char* receiver_ip, const char* server_ip, int client_port, int server_port, int party_id, TimingStats& stats);

    uint64_t get_bytes_sent() const {return total_bytes_sent_;};
    uint64_t get_bytes_received() const {return total_bytes_received_;};
    void reset_counters() {
        total_bytes_received_ = 0;
        total_bytes_sent_ = 0;
    }

private:

    uint64_t total_bytes_sent_;
    uint64_t total_bytes_received_;
};

class ProtocolExecutorServer{
public:    

    ComparisonAlgorithm comparison_algorithm_;
    EqualityAlgorithm equality_algorithm_;
    
    int execute_server_computation(const char* server_ip, int port, int num_symbols, TimingStats& stats);

    uint64_t get_bytes_sent() const {return total_bytes_sent_;};
    uint64_t get_bytes_received() const {return total_bytes_received_;};
    void reset_counters() {
        total_bytes_received_ = 0;
        total_bytes_sent_ = 0;
    }

private:

    uint64_t total_bytes_sent_;
    uint64_t total_bytes_received_;

};