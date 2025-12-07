#include "protocol_executor.hpp"

int ProtocolExecutorParty::execute_client_computation(int num_symbols, std::vector<uint32_t> my_value_vector, const char* receiver_ip, const char* server_ip, int client_port, int server_port, int party_id, TimingStats& stats, int num_interest){
    
    std::chrono::time_point total_start_time = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> socket_setup_duration(0);
    std::chrono::duration<double, std::milli> communication_duration(0);
    std::chrono::duration<double, std::milli> computation_duration(0);

    // connecting with another client 
    std::chrono::time_point socket_setup_start_time = std::chrono::high_resolution_clock::now();
    int client_sock; 
    int listen_sock; 
    sockaddr_in receiver_addr;
    if(party_id == 0){
        receiver_addr.sin_family = AF_INET;
        receiver_addr.sin_port = htons(client_port);
        inet_pton(AF_INET, receiver_ip, &receiver_addr.sin_addr);
        std::cerr<< "Client 0 : Connecting to client 1 on " << receiver_ip << " : " << client_port << std::endl;
        while(true) { 
            client_sock = socket(AF_INET, SOCK_STREAM, 0);
            if(connect(client_sock, (sockaddr*) &receiver_addr, sizeof(receiver_addr)) == 0) {
                break;
            }
        }
        std::cerr<< "Client 0 : Succeeded to connect to client 1 on " << receiver_ip << " : " << client_port << std::endl; 
    }else {
        listen_sock = socket(AF_INET, SOCK_STREAM, 0);
        sockaddr_in listen_addr;
        listen_addr.sin_family = AF_INET;
        listen_addr.sin_port = htons(client_port);
        inet_pton(AF_INET, "127.0.0.1", &listen_addr.sin_addr);
        int opt = 1;
        setsockopt(listen_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
        if(bind(listen_sock, (sockaddr*) &listen_addr, sizeof(listen_addr)) < 0) {
            std::cerr << "Client 1 : Failed to bind to listen port " << client_port << std::endl;
        }
        if(listen(listen_sock, 1) < 0) {
            std::cerr<< "Client 1 : Failed to listen on port " << client_port << std::endl;
            return -1;
        }
        socklen_t adddr_len = sizeof(listen_addr);
        client_sock = accept(listen_sock, (sockaddr*) &listen_addr, &adddr_len);
        std::cout << "Client 1 : Succeeded to connect to another client" << std::endl;
        close(listen_sock);
    }
    socket_setup_duration += std::chrono::high_resolution_clock::now() - socket_setup_start_time;


    // computing the boolean shares of the input values
    std::chrono::time_point computation_start_time = std::chrono::high_resolution_clock::now();
    std::vector<uint32_t> sent_bool_share_vector(num_symbols), local_bool_share_vector(num_symbols);
    
    std::vector<std::future<void>> bool_shares_vector_futures;
    bool_shares_vector_futures.reserve(num_symbols);
    for(int i = 0; i < num_symbols; ++i) {
        bool_shares_vector_futures.emplace_back(
            thread_pool_.enqueue([&, i] {
                BooleanShares bool_shares = share_value(my_value_vector[i]);
                sent_bool_share_vector[i] = bool_shares.s1;
                local_bool_share_vector[i] = bool_shares.s0;
            })
        );
    }
    for(auto& future : bool_shares_vector_futures) {
        future.get();
    }

    computation_duration += std::chrono::high_resolution_clock::now() - computation_start_time;
    std::cout << "Client " << party_id << " : Generated the boolean shares" << std::endl;


    // sending and receiving the boolean share with the other client
    std::chrono::time_point communication_start_time = std::chrono::high_resolution_clock::now();
    int sent_bytes, received_bytes;
    std::vector<uint32_t> received_bool_share_vector(num_symbols);
    if(party_id == 0) {
        sent_bytes = send_value_vector(client_sock, sent_bool_share_vector);
        if(sent_bytes == 0) {
            return -1;
        }
        total_bytes_sent_ += sent_bytes;

        received_bytes = recv_value_vector(client_sock, received_bool_share_vector);
        if(received_bytes == 0) {
            return -1;
        }
        total_bytes_received_ += received_bytes;
    }else {
        received_bytes = recv_value_vector(client_sock, received_bool_share_vector);
        if(received_bytes == 0) {
            return -1;
        }
        total_bytes_received_ += received_bytes;

        sent_bytes = send_value_vector(client_sock, sent_bool_share_vector);
        if(sent_bytes == 0) {
            return -1;
        }
        total_bytes_sent_ += sent_bytes;
    }
    communication_duration += std::chrono::high_resolution_clock::now() - communication_start_time;
    std::cout << "Client " << party_id << " : Sent and received the boolean shares with the other client" << std::endl;


    // computing the initial results of equality test
    computation_start_time = std::chrono::high_resolution_clock::now();
    std::vector<uint32_t> equality_initial_result_vector(num_symbols);
    
    std::vector<std::future<void>> equality_initial_result_vector_futures;
    equality_initial_result_vector_futures.reserve(num_symbols);
    for(int i = 0; i < num_symbols; ++i) {
        equality_initial_result_vector_futures.emplace_back(
            thread_pool_.enqueue([&, i] {
                equality_initial_result_vector[i] = equality_algorithm_.equality_initial(received_bool_share_vector[i], local_bool_share_vector[i]);
            })
        );
    }
    for(auto& future : equality_initial_result_vector_futures) {
        future.get();
    }

    computation_duration += std::chrono::high_resolution_clock::now() - computation_start_time;
    std::cout << "Client " << party_id << " : Generated the initial results of equality test" << std::endl;


    // connecting to the server
    socket_setup_start_time = std::chrono::high_resolution_clock::now();
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(server_port);
    inet_pton(AF_INET, server_ip, &server_addr.sin_addr);
    std::cout << "Client" << party_id << " : Connecting to " << server_ip << ":" << server_port << std::endl; 
    while(true) {
        if(connect(server_sock, (sockaddr*) &server_addr, sizeof(server_addr)) == 0) {
            break;
        }
    }
    socket_setup_duration += std::chrono::high_resolution_clock::now() - socket_setup_start_time;
    std::cout << "Client" << party_id << " : Succeeded to connect to server on " << server_ip << ":" << server_port << std::endl;

    
    // sending the initial results of equality algorithm to the server
    communication_start_time = std::chrono::high_resolution_clock::now();
    sent_bytes = send(server_sock, &party_id, sizeof(int), 0);
    total_bytes_sent_ += sent_bytes;

    sent_bytes += send_value_vector(server_sock, equality_initial_result_vector);
    if(sent_bytes == 0) {
        return -1;
    }
    total_bytes_sent_ += sent_bytes;
    std::cout << "Client" << party_id << " : Sent the initial results of equality test to server on " << server_ip << ":" << server_port << std::endl;


    // receiving the final results of equality algorithm to the server
    std::vector<uint8_t> equality_final_result_vector(num_symbols);
    received_bytes = recv_bool_vector(server_sock, equality_final_result_vector);
    if(received_bytes == 0) {
        return -1;
    }

    total_bytes_received_ += received_bytes;
    communication_duration += std::chrono::high_resolution_clock::now() - communication_start_time;
    std::cout << "Client" << party_id << " : Receive the final results of equality test from server on " << server_ip << ":" << server_port << std::endl;

    
    // computing the additive shares
    computation_start_time = std::chrono::high_resolution_clock::now();
    std::vector<FieldVector> sent_add_share(num_interest), local_add_share(num_interest);

    std::vector<std::future<void>> add_share_vector_futures;
    add_share_vector_futures.reserve(num_interest);
    for(int i = 0; i < num_interest; ++i) {
        add_share_vector_futures.emplace_back(
            thread_pool_.enqueue([&, i] {
                FieldVector add_field_vector = int_to_field_vector(my_value_vector[i]);
                AdditiveShares add_shares = share_field_vector(add_field_vector);
                local_add_share[i] = add_shares.s0;
                sent_add_share[i] = add_shares.s1;
            })
        );
    }
    for(auto& future : add_share_vector_futures) {
        future.get();
    }

    computation_duration += std::chrono::high_resolution_clock::now() - computation_start_time;
    std::cout << "Client " << party_id << " : Generated the additive shares" << std::endl;


    // sending and receiving the additive share with the other client
    communication_start_time = std::chrono::high_resolution_clock::now();
    std::vector<FieldVector> received_add_share(num_interest);
    received_add_share[0].resize(VECTOR_SIZE_BITS);
    if(party_id == 0) {
        sent_bytes = send_field_vector_vector(client_sock, sent_add_share);
        if(sent_bytes == 0) {
            return -1;
        }
        total_bytes_sent_ += sent_bytes;

        received_bytes = recv_field_vector_vector(client_sock, received_add_share);
        if(received_bytes == 0) {
            return -1;
        }
        total_bytes_received_ += received_bytes;
    }else {
        received_bytes = recv_field_vector_vector(client_sock, received_add_share);
        if(received_bytes == 0) {
            return -1;
        }
        total_bytes_received_ += received_bytes;

        sent_bytes = send_field_vector_vector(client_sock, sent_add_share);
        if(sent_bytes == 0) {
            return -1;
        }
        total_bytes_sent_ += sent_bytes;
    }
    communication_duration += std::chrono::high_resolution_clock::now() - communication_start_time;
    close(client_sock);
    std::cout << "Client " << party_id << " : Sent and received the additive shares with the other client" << std::endl;

    // computing the initial results of comparison algorithm
    computation_start_time = std::chrono::high_resolution_clock::now();
    std::vector<InitialResult> comparison_initial_results_vector(num_interest);
    std::vector<std::future<void>> comparison_initial_results_vector_futures;
    comparison_initial_results_vector_futures.reserve(num_symbols);
    for(int i = 0; i < num_interest; ++i) {
        comparison_initial_results_vector_futures.emplace_back(
            thread_pool_.enqueue([&, i, party_id] {
                if(party_id == 0) {
                    comparison_initial_results_vector[i] = comparison_algorithm_.comparison_initial0(local_add_share[i], received_add_share[i]);
                }else {
                    comparison_initial_results_vector[i] = comparison_algorithm_.comparison_initial1(received_add_share[i], local_add_share[i]);
                }
            })
        );
    }
    for(auto& future : comparison_initial_results_vector_futures) {
        future.get();
    }

    computation_duration += std::chrono::high_resolution_clock::now() - computation_start_time;
    std::cout << "Client " << party_id << " : Generated the initial results of minimum comparison" << std::endl;


    // sending the computed initial result of comparison algorithm to the server
    communication_start_time = std::chrono::high_resolution_clock::now();
    sent_bytes = send_initial_results(server_sock, comparison_initial_results_vector);
    if(sent_bytes == 0) {
        return -1;
    }
    total_bytes_sent_ += sent_bytes;
    std::cout << "Client" << party_id << " : Send the initial results of minimum comparison from server on " << server_ip << ":" << server_port << std::endl;



    // receiving the final result of comparison algorithm from the server
    std::vector<uint8_t> comparison_final_result_vector(num_interest); 
    received_bytes = receive_final_results(server_sock, comparison_final_result_vector);
    if(received_bytes == 0) {
        return -1;
    }
    total_bytes_received_ += received_bytes;
    communication_duration += std::chrono::high_resolution_clock::now() - communication_start_time;

    close(server_sock);

    stats.socket_setup_ms = socket_setup_duration.count();
    stats.computation_ms = computation_duration.count();
    stats.communication_ms = communication_duration.count();
    stats.total_ms = std::chrono::duration<double, std::milli>(std::chrono::high_resolution_clock::now() - total_start_time).count();

    return 0;
}




int ProtocolExecutorServer::execute_server_computation(const char* server_ip, int port, int num_symbols, TimingStats& stats, int num_interest) {
    
    std::chrono::time_point total_start_time = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> socket_setup_duration(0);
    std::chrono::duration<double, std::milli> communication_duration(0);
    std::chrono::duration<double, std::milli> computation_duration(0);

    // setting up the listening socket
    std::chrono::time_point socket_start_time = std::chrono::high_resolution_clock::now();
    int listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in listen_addr;
    listen_addr.sin_family = AF_INET;
    listen_addr.sin_port = htons(port);
    inet_pton(AF_INET, server_ip, &listen_addr.sin_addr);
    int opt = 1; 
    setsockopt(listen_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    if(bind(listen_sock, (sockaddr*) &listen_addr, sizeof(listen_addr)) < 0) {
        std::cerr << "Server: Failed to bind to listen port " << port << std::endl;
        return -1;
    }

    if(listen(listen_sock, 2) < 0) {
        std::cerr << "Server: Failed to listen on port " << port << std::endl;
        return -1;
    }


    // connect to two clients
    sockaddr_in client_addr_first, client_addr_second;
    socklen_t client_len = sizeof(client_addr_first);
    std::cout << "Server : Waiting for client 0's connection " << std::endl;
    int client_sock0 = accept(listen_sock, (sockaddr*) &client_addr_first, &client_len);
    std::cout << "Server : Client 0 connected " << std::endl;

    std::cout << "Server : Waiting for client 1's connection " << std::endl;
    int client_sock1 = accept(listen_sock, (sockaddr*) &client_addr_second, &client_len);
    std::cout << "Server : Client 1 connected " << std::endl;
    socket_setup_duration += std::chrono::high_resolution_clock::now() - socket_start_time; 


    // receive the ids and the initial results of equality algorithm from two clients
    std::chrono::time_point communication_start_time = std::chrono::high_resolution_clock::now();
    int party_id0, party_id1;
    int received_bytes = recv(client_sock0, &party_id0, sizeof(int), MSG_WAITALL);
    total_bytes_received_ += received_bytes;

    received_bytes = recv(client_sock1, &party_id1, sizeof(int), MSG_WAITALL);
    total_bytes_received_ += received_bytes;
    std::cout << "Server : Received the clients' ids " << std::endl;

    if(party_id0 == 1 && party_id1 == 0) {
        int tmp = client_sock0;
        client_sock0 = client_sock1;
        client_sock1 = tmp;
    }

    std::vector<uint32_t> euqality_initial_result_vector0(num_symbols), euqality_initial_result_vector1(num_symbols);
    received_bytes = recv_value_vector(client_sock0, euqality_initial_result_vector0);
    if(received_bytes == 0) {
        std::cerr << "Server: Failed to receive the initial results of equality algorithm from the client 0" << std::endl;
        return -1;
    }
    total_bytes_received_ += received_bytes;

    received_bytes = recv_value_vector(client_sock1, euqality_initial_result_vector1);
    if(received_bytes == 0) {
        std::cerr << "Server: Failed to receive the initial results of equality algorithm from the client 1" << std::endl;
        return -1;
    }
    total_bytes_received_ += received_bytes;
    communication_duration += std::chrono::high_resolution_clock::now() - communication_start_time;
    std::cout << "Server : Received the clients' initial results" << std::endl;


    // computing the final results of equality algorithm
    std::chrono::time_point computation_start_time = std::chrono::high_resolution_clock::now();
    std::vector<uint32_t> euqality_initial_result_vector(num_symbols);
    std::vector<uint8_t> equality_final_result_vector(num_symbols);
    
    std::vector<std::future<void>> equality_final_result_vector_futures;
    equality_final_result_vector_futures.reserve(num_symbols);

    for(int i = 0; i < num_symbols; ++i) {
        equality_final_result_vector_futures.emplace_back(
            thread_pool_.enqueue([&, i] {
                uint32_t reconstructed_val = reconstruct_value(euqality_initial_result_vector0[i], euqality_initial_result_vector1[i]);
                equality_final_result_vector[i] = equality_algorithm_.equality_final(reconstructed_val);
            })
        );
    }

    for(auto& future : equality_final_result_vector_futures) {
        future.get();
    }

    computation_duration += std::chrono::high_resolution_clock::now() - computation_start_time;


    // sending final result of equality algorithm to party0 and party1
    communication_start_time = std::chrono::high_resolution_clock::now();
    int sent_bytes = send_bool_vector(client_sock0, equality_final_result_vector);
    if(sent_bytes == 0) {
        std::cerr << "Server: Failed to send the final results of the equality algorithm to client 0" << std::endl;
        return -1;
    }
    total_bytes_sent_ += sent_bytes;

    sent_bytes = send_bool_vector(client_sock1, equality_final_result_vector);
    if(sent_bytes == 0) {
        std::cerr << "Server: Failed to send the final results of the equality algorithm to client 1" << std::endl;
        return -1;
    }
    total_bytes_sent_ += sent_bytes;
    std::cout << "Server : Sent the final results to clients" << std::endl;


    // receiving initial results of comparison algorithm from client0 and client1
    std::vector<InitialResult> comparison_initial_result_vector0(num_interest), comparison_initial_result_vector1(num_interest);
    received_bytes = receive_initial_results(client_sock0, comparison_initial_result_vector0);
    if(received_bytes == 0) {
        std::cerr << "Server: Failed to receive the initial results of the comparison algorithm from client 0" << std::endl;
        return -1;
    } 
    total_bytes_received_ += received_bytes;

    received_bytes = receive_initial_results(client_sock1, comparison_initial_result_vector1);
    if(received_bytes == 0) {
        std::cerr << "Server: Failed to receive the initial results of the comparison algorithm from client 1" << std::endl;
        return -1;
    } 
    total_bytes_received_ += received_bytes;
    communication_duration += std::chrono::high_resolution_clock::now() - communication_start_time;


    // computing final results of comparison algorithm
    computation_start_time = std::chrono::high_resolution_clock::now();
    std::vector<FinalResult> comparison_initial_result_vector(num_interest);
    std::vector<uint8_t> comparison_final_result_vector0(num_interest);
    std::vector<uint8_t> comparison_final_result_vector1(num_interest);

    std::vector<std::future<void>> comparison_final_result_vector_futures;
    comparison_final_result_vector_futures.reserve(num_interest);

    for(int i = 0; i < num_interest; ++i) {
        comparison_final_result_vector_futures.emplace_back(
            thread_pool_.enqueue([&, i] {
                FieldVector d0_reconstructed = reconstruct_field_vector(comparison_initial_result_vector0[i].d0, comparison_initial_result_vector1[i].d0);
                FieldVector d1_reconstructed = reconstruct_field_vector(comparison_initial_result_vector0[i].d1, comparison_initial_result_vector1[i].d1);
                FinalResult comparison_final_result = comparison_algorithm_.comparison_final(d0_reconstructed, d1_reconstructed);
                comparison_final_result_vector0[i] = comparison_final_result.b0;
                comparison_final_result_vector1[i] = comparison_final_result.b1;
            })
        );
    }

    for(auto& future : comparison_final_result_vector_futures) {
        future.get();
    }

    computation_duration += std::chrono::high_resolution_clock::now() - computation_start_time;


    // sending final results of comparison algorithm to party0 and party1
    communication_start_time = std::chrono::high_resolution_clock::now();
    sent_bytes = send_final_results(client_sock0, comparison_final_result_vector0);
    if(sent_bytes == 0) {
        std::cerr << "Server: Failed to send the final results of the comparison algorithm to client 1" << std::endl;
        return -1;
    }
    total_bytes_sent_ += sent_bytes;

    sent_bytes = send_final_results(client_sock1, comparison_final_result_vector1);
    if(sent_bytes == 0) {
        std::cerr << "Server: Failed to send the final results of the comparison algorithm to client 1" << std::endl;
        return -1;
    }
    total_bytes_sent_ += sent_bytes;
    communication_duration += std::chrono::high_resolution_clock::now() - communication_start_time;

    close(listen_sock);
    close(client_sock0);
    close(client_sock1);

    stats.socket_setup_ms = socket_setup_duration.count();
    stats.computation_ms = computation_duration.count();
    stats.communication_ms = communication_duration.count();
    stats.total_ms = std::chrono::duration<double, std::milli>(std::chrono::high_resolution_clock::now() - total_start_time).count();
    
    return 0;
}   