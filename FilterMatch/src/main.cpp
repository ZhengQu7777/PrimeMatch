#include "protocol_executor.hpp"
#include <iomanip>

using namespace std::chrono;

void print_usage() {
    std::cerr << "Role 'server': server <listen_ip> <port>" << std::endl;
    std::cerr << "Role 'client': client <party_id> <another_client_ip> <client_port> <server_ip> <server_port>" << std::endl;
}


int main(int argc, char* argv[]) {
    
    std::string role = argv[1];
    // const std::vector<int> interest_workloads = {100};
    const std::vector<int> interest_workloads = {1, 10, 100, 1000, 10000};
    const std::vector<int> workloads = {10000};
    // const std::vector<int> workloads = {1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000};
    const int runs_per_symbol = 10;

    if(role == "server") {
        if(argc != 4) {
            print_usage();
            return -1;
        }
        const char* listen_ip = argv[2];
        int port = std::stoi(argv[3]);

        
        ProtocolExecutorServer server;
        std::vector<double> results_socket_setup_ms;
        std::vector<double> results_computation_ms;
        std::vector<double> results_communication_ms;
        std::vector<double> results_total_time_ms;
        std::vector<uint64_t> results_total_sent;
        std::vector<uint64_t> results_total_received;

        for(int num_interest : interest_workloads) {  

            for(int num_symbols : workloads) {
            
            double sum_socket = 0.0, sum_compute = 0.0, sum_comm = 0.0, sum_total = 0.0;
            uint64_t sum_sent = 0, sum_recv = 0;

                for(int r = 0; r < runs_per_symbol; ++r) {

                    server.reset_counters();
                    TimingStats stats_run;
                    std::cout << "Server : Now ready for execute " << num_symbols
                            << " symbols (run " << (r + 1) << "/" << runs_per_symbol << ")" << std::endl; 
                    if(server.execute_server_computation(listen_ip, port, num_symbols, stats_run, num_interest) == -1) {
                        return -1;
                    }
                    std::cout << "Server : " << num_symbols << " symbols completed (run "
                            << (r + 1) << "/" << runs_per_symbol << ")" << std::endl;

                    sum_socket += stats_run.socket_setup_ms;
                    sum_compute += stats_run.computation_ms;
                    sum_comm    += stats_run.communication_ms;
                    sum_total   += stats_run.total_ms;
                    sum_sent    += server.get_bytes_sent();
                    sum_recv    += server.get_bytes_received();

                }

                results_socket_setup_ms.push_back(sum_socket / runs_per_symbol);
                results_computation_ms.push_back(sum_compute / runs_per_symbol);
                results_communication_ms.push_back(sum_comm / runs_per_symbol);
                results_total_time_ms.push_back(sum_total / runs_per_symbol);
                results_total_sent.push_back(sum_sent / runs_per_symbol);
                results_total_received.push_back(sum_recv / runs_per_symbol);
            }
        }

        std::cout << " Final performance report for server " << ":" << std::endl;
        std::cout << std::string(150, '-') << std::endl;
        std::cout << std::left
                  << std::setw(15) << "Symbols"
                  << std::setw(20) << "Socket (ms)"
                  << std::setw(20) << "Compute (ms)"
                  << std::setw(20) << "Comm (ms)"
                  << std::setw(20) << "Total Time (ms)"
                  << std::setw(20) << "Total Sent (KB)"
                  << std::setw(20) << "Total Rcvd (KB)"
                  << std::endl;
        std::cout << std::string(150, '-') << std::endl;

        for (size_t i = 0; i < interest_workloads.size(); ++i) {
            std::cout << std::fixed << std::setprecision(2)
                      << std::setw(15) << interest_workloads[i]
                      << std::setw(20) << results_socket_setup_ms[i]
                      << std::setw(20) << results_computation_ms[i]
                      << std::setw(20) << results_communication_ms[i]
                      << std::setw(20) << results_total_time_ms[i]
                      << std::setw(20) << results_total_sent[i] / 1024.0
                      << std::setw(20) << results_total_received[i] / 1024.0
                      << std::endl;
        }

        // for (size_t i = 0; i < workloads.size(); ++i) {
        //     std::cout << std::fixed << std::setprecision(2)
        //               << std::setw(15) << workloads[i]
        //               << std::setw(20) << results_socket_setup_ms[i]
        //               << std::setw(20) << results_computation_ms[i]
        //               << std::setw(20) << results_communication_ms[i]
        //               << std::setw(20) << results_total_time_ms[i]
        //               << std::setw(20) << results_total_sent[i] / 1024.0
        //               << std::setw(20) << results_total_received[i] / 1024.0
        //               << std::endl;
        // }
        std::cout << std::string(150, '-') << std::endl;

    }else if(role == "client") {
        if(argc != 7) {
            print_usage();
            return -1;
        }
        int party_id = std::stoi(argv[2]);
        const char* another_client_ip = argv[3];
        int client_port = std::stoi(argv[4]);

        const char* server_ip = argv[5];
        int server_port = std::stoi(argv[6]);

        ProtocolExecutorParty party;
        std::vector<double> results_socket_setup_ms;
        std::vector<double> results_computation_ms;
        std::vector<double> results_communication_ms;
        std::vector<double> results_total_time_ms;
        std::vector<uint64_t> results_total_sent;
        std::vector<uint64_t> results_total_received;

        for(int num_inerest : interest_workloads) {
            double sum_socket = 0.0, sum_compute = 0.0, sum_comm = 0.0, sum_total = 0.0;
            uint64_t sum_sent = 0, sum_recv = 0;

            for(int num_symbols : workloads) {
                

                for(int r = 0; r < runs_per_symbol; ++r) {
                    party.reset_counters();
            
                    std::vector<uint32_t> my_value_vector(num_symbols);
                    for(int i = 0; i < num_symbols; ++i) {
                        my_value_vector[i] = generate_random_value();
                    }

                    TimingStats stats_run;
                    std::cout << "Client " << party_id << ": Now ready for execute " << num_symbols
                            << " symbols (run " << (r + 1) << "/" << runs_per_symbol << ") " << std::endl; 
                    if(party.execute_client_computation(num_symbols, my_value_vector, another_client_ip, server_ip, client_port, server_port, party_id, stats_run, num_inerest) == -1) {
                        return -1;
                    }
                    std::cout << "Client " << party_id << ": " << num_symbols << " symbols completed (run "
                            << (r + 1) << "/" << runs_per_symbol << ")." << std::endl;

                    sum_socket += stats_run.socket_setup_ms;
                    sum_compute += stats_run.computation_ms;
                    sum_comm    += stats_run.communication_ms;
                    sum_total   += stats_run.total_ms;
                    sum_sent    += party.get_bytes_sent();
                    sum_recv    += party.get_bytes_received();
                }

                results_socket_setup_ms.push_back(sum_socket / runs_per_symbol);
                results_computation_ms.push_back(sum_compute / runs_per_symbol);
                results_communication_ms.push_back(sum_comm / runs_per_symbol);
                results_total_time_ms.push_back(sum_total / runs_per_symbol);
                results_total_sent.push_back(sum_sent / runs_per_symbol);
                results_total_received.push_back(sum_recv / runs_per_symbol);
            }
        }
        

        std::cout << " Final performance report for client " << party_id << ":" << std::endl;
        std::cout << std::string(150, '-') << std::endl;
        std::cout << std::left
                  << std::setw(15) << "Symbols"
                  << std::setw(20) << "Socket (ms)"
                  << std::setw(20) << "Compute (ms)"
                  << std::setw(20) << "Comm (ms)"
                  << std::setw(20) << "Total Time (ms)"
                  << std::setw(20) << "Total Sent (KB)"
                  << std::setw(20) << "Total Rcvd (KB)"
                  << std::endl;
        std::cout << std::string(150, '-') << std::endl;

        for (size_t i = 0; i < interest_workloads.size(); ++i) {
            std::cout << std::fixed << std::setprecision(2)
                      << std::setw(15) << interest_workloads[i]
                      << std::setw(20) << results_socket_setup_ms[i]
                      << std::setw(20) << results_computation_ms[i]
                      << std::setw(20) << results_communication_ms[i]
                      << std::setw(20) << results_total_time_ms[i]
                      << std::setw(20) << results_total_sent[i] / 1024.0
                      << std::setw(20) << results_total_received[i] / 1024.0
                      << std::endl;
        }

        // for (size_t i = 0; i < workloads.size(); ++i) {
        //     std::cout << std::fixed << std::setprecision(2)
        //               << std::setw(15) << workloads[i]
        //               << std::setw(20) << results_socket_setup_ms[i]
        //               << std::setw(20) << results_computation_ms[i]
        //               << std::setw(20) << results_communication_ms[i]
        //               << std::setw(20) << results_total_time_ms[i]
        //               << std::setw(20) << results_total_sent[i] / 1024.0
        //               << std::setw(20) << results_total_received[i] / 1024.0
        //               << std::endl;
        // }

        std::cout << std::string(150, '-') << std::endl;
    }else {
        return -1;
    }
    return 0;
}