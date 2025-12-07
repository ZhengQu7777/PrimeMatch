#include "protocol_executor.hpp"


int ProtocolExecutorParty::execute_client_computation(int num_symbols, std::vector<uint32_t> my_values, const char* receiver_ip, const char* server_ip, int client_port, int server_port, int party_id, TimingStats& stats) {
    std::chrono::time_point total_start_time = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> socket_setup_duration(0);
    std::chrono::duration<double, std::milli> communication_duration(0);
    std::chrono::duration<double, std::milli> computation_duration(0);

    std::chrono::time_point socket_start_time = std::chrono::high_resolution_clock::now();
    int my_sock;
    int listen_sock;
    sockaddr_in receiver_addr;

    if(party_id == 0) {
        receiver_addr.sin_family = AF_INET;
        receiver_addr.sin_port = htons(client_port);
        inet_pton(AF_INET, receiver_ip, &receiver_addr.sin_addr);
        std::cout << "Client 0 : Connecting to client 1 on " << receiver_ip << " : " << client_port << std::endl; 
        while(true) {
            my_sock = socket(AF_INET, SOCK_STREAM, 0);
            if(connect(my_sock, (sockaddr*) &receiver_addr, sizeof(receiver_addr)) == 0) { 
                break;
            }
        }
        std::cout << "Client 0 : Succeeded to connect to client 1 on " << receiver_ip << " : " << client_port << std::endl; 
    }else {
        listen_sock = socket(AF_INET, SOCK_STREAM, 0);
        sockaddr_in listen_addr;
        listen_addr.sin_family = AF_INET;
        listen_addr.sin_port = htons(client_port);
        inet_pton(AF_INET, "127.0.0.1", &listen_addr.sin_addr);
        int opt = 1;
        setsockopt(listen_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
        if(bind(listen_sock, (sockaddr*) &listen_addr, sizeof(listen_addr) ) < 0) {
            std::cerr << "Client 1 : Failed to bind to listen port " << client_port << std::endl;
            return -1;
        }
        if(listen(listen_sock, 1) < 0) {
            std::cerr<< "Client 1 : Failed to listen on port " << client_port << std::endl;
            return -1;
        }
        socklen_t addr_len = sizeof(receiver_addr);
        my_sock = accept(listen_sock, (sockaddr*) &receiver_addr, &addr_len);
        std::cout << "Client 1 : Succeeded to connect to another client" << std::endl;
        close(listen_sock);
    }
    socket_setup_duration += std::chrono::high_resolution_clock::now() - socket_start_time;


    
    std::chrono::time_point compute_start_time = std::chrono::high_resolution_clock::now();
    AdditiveShares add_shares;
    std::vector<FieldVector> sent_add_share_vector(num_symbols), local_add_share_vector(num_symbols);

    std::vector<std::future<void>> add_shares_future_vector;
    add_shares_future_vector.reserve(num_symbols);

    for(int i = 0; i < num_symbols; ++i) {
        add_shares_future_vector.emplace_back(
            thread_pool_.enqueue([&, i] {
                FieldVector original_vector = int_to_field_vector(my_values[i]);
                AdditiveShares add_shares = share_field_vector(original_vector);
                sent_add_share_vector[i] = add_shares.s1;
                local_add_share_vector[i] = add_shares.s0;
            })
        );
    }

    for(auto& future : add_shares_future_vector) {
        future.get();
    }

    computation_duration += std::chrono::high_resolution_clock::now() - compute_start_time;
    std::cout << "Client " << party_id << " : Generated the additive shares" << std::endl;

    std::chrono::time_point comm_start_time = std::chrono::high_resolution_clock::now();
    int sent_bytes, received_bytes;
    std::vector<FieldVector> received_add_share_vector(num_symbols);
    if(party_id == 0) {
        sent_bytes = send_additive_shares(my_sock, sent_add_share_vector);
        if(sent_bytes == 0) {
            return -1;
        }
        total_bytes_sent_ += sent_bytes;
         
        received_bytes = receive_additive_shares(my_sock, received_add_share_vector);
        if(received_bytes == 0) {
            return -1;
        }
        total_bytes_received_ += received_bytes;
    }else {
        received_bytes = receive_additive_shares(my_sock, received_add_share_vector);
        if(received_bytes == 0) {
            return -1;
        }
        total_bytes_received_ += received_bytes;

        sent_bytes = send_additive_shares(my_sock, sent_add_share_vector);
        if(sent_bytes == 0) {
            return -1;
        }
        total_bytes_sent_ += sent_bytes;
    }
    communication_duration += std::chrono::high_resolution_clock::now() - comm_start_time;
    std::cout << "Client " << party_id << " : Sent and received the additive shares with the other client" << std::endl;
    close(my_sock);
    

    
    

    compute_start_time = std::chrono::high_resolution_clock::now();
    std::vector<std::future<void>> initial_results_vector_futures;
    initial_results_vector_futures.reserve(num_symbols);

    std::vector<InitialResult> initial_results_vector(num_symbols);   
    for(int i = 0; i < num_symbols; ++i) {
        initial_results_vector_futures.emplace_back(
            thread_pool_.enqueue([&, i] {
                if(party_id == 0) {
                    initial_results_vector[i] = comparison_algorithm_.comparison_initial0(local_add_share_vector[i], received_add_share_vector[i]);
                }else {
                    initial_results_vector[i] = comparison_algorithm_.comparison_initial1(received_add_share_vector[i], local_add_share_vector[i]);
                }
            })
        );
    }

    for(auto& future : initial_results_vector_futures) {
        future.get();
    }
    
    computation_duration += std::chrono::high_resolution_clock::now() - compute_start_time;
    std::cout << "Clients" << party_id << " : Generated the Initial Results " << std::endl;


    socket_start_time = std::chrono::high_resolution_clock::now();
    my_sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(server_port);
    inet_pton(AF_INET, server_ip, &server_addr.sin_addr);
    std::cout << "Client" << party_id << " : Connecting to " << server_ip << ":" << server_port << std::endl; 
    while(true) {
        if(connect(my_sock, (sockaddr*) &server_addr, sizeof(server_addr)) == 0) {
            break;
        }
    }
    socket_setup_duration += std::chrono::high_resolution_clock::now() - socket_start_time;
    std::cout << "Client" << party_id << " : Succeeded to connect to server on " << server_ip << ":" << server_port << std::endl;

    comm_start_time = std::chrono::high_resolution_clock::now();
    sent_bytes = send(my_sock, &party_id, sizeof(int), 0);
    total_bytes_sent_ += sent_bytes;


    // sending the computed initial result of comparison algorithm to the server
    sent_bytes = send_initial_results(my_sock, initial_results_vector);
    total_bytes_sent_ += sent_bytes;

    std::vector<uint8_t> results(num_symbols); 
    received_bytes = receive_final_results(my_sock, results);
    
    total_bytes_received_ += received_bytes;
    communication_duration += std::chrono::high_resolution_clock::now() - comm_start_time;
    std::cout << "Client" << party_id << " : Sent the initial results to server on " << server_ip << ":" << server_port << std::endl;

    close(my_sock);

    stats.socket_setup_ms = socket_setup_duration.count();
    stats.computation_ms = computation_duration.count();
    stats.communication_ms = communication_duration.count();
    stats.total_ms = std::chrono::duration<double, std::milli>(std::chrono::high_resolution_clock::now() - total_start_time).count();
    
    return 0;
}




int ProtocolExecutorServer::execute_server_computation(const char* server_ip, int listen_port, int num_symbols, TimingStats& stats) {
    
    std::chrono::time_point total_start_time = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> socket_setup_duration(0);
    std::chrono::duration<double, std::milli> communication_duration(0);
    std::chrono::duration<double, std::milli> computation_duration(0);


    // set up the listening socket
    std::chrono::time_point socket_start_time = std::chrono::high_resolution_clock::now();
    int listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in listen_addr;
    listen_addr.sin_family = AF_INET;
    listen_addr.sin_port = htons(listen_port);
    inet_pton(AF_INET, server_ip, &listen_addr.sin_addr);
    int opt = 1; 
    setsockopt(listen_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    if(bind(listen_sock, (sockaddr*) &listen_addr, sizeof(listen_addr)) < 0) {
        std::cerr << "Server : Failed to bind to listen port " << listen_port << std::endl;
        return -1;
    }
    if(listen(listen_sock, 2) < 0) {
        std::cerr << "Server : Failed to listen on port " << listen_port << std::endl;
        return -1;
    }
    

    // connect to two clients
    sockaddr_in client_addr_first, client_addr_second;
    socklen_t client_len = sizeof(client_addr_first);
    std::cout << "Server : waiting for client 0's connection " << std::endl;
    int client_sock0 = accept(listen_sock, (sockaddr*) &client_addr_first, &client_len);
    std::cout << "Server : client 0 connected " << std::endl;

    std::cout << "Server : waiting for client 1's connection " << std::endl;
    int client_sock1 = accept(listen_sock, (sockaddr*) &client_addr_second, &client_len);
    std::cout << "Server : client 1 connected " << std::endl;
    socket_setup_duration += std::chrono::high_resolution_clock::now() - socket_start_time; 


    // receive the ids and the initial results from two clients
    std::chrono::time_point comm_start_time = std::chrono::high_resolution_clock::now();
    int party_id0, party_id1;
    int received_bytes = recv(client_sock0, &party_id0, sizeof(int), MSG_WAITALL);
    total_bytes_received_ += received_bytes;
    received_bytes = recv(client_sock1, &party_id1, sizeof(int), MSG_WAITALL);
    total_bytes_received_ += received_bytes;

    if(party_id0 == 1 && party_id1 == 0) {
        int tmp = client_sock0;
        client_sock0 = client_sock1;
        client_sock1 = tmp;
    }
    std::cout << "Server : Received the clients' ids " << std::endl;

    std::vector<InitialResult> initial_results_vector0(num_symbols), initial_results_vector1(num_symbols);
    received_bytes = receive_initial_results(client_sock0, initial_results_vector0);
    if(received_bytes == 0) {
        return -1;
    }
    total_bytes_received_ += received_bytes;

    received_bytes = receive_initial_results(client_sock1, initial_results_vector1);
    if(received_bytes == 0) {
        return -1;
    }
    total_bytes_received_ += received_bytes;
    communication_duration += std::chrono::high_resolution_clock::now() - comm_start_time;
    std::cout << "Server : Received the clients' initial results" << std::endl;


    // compute the final results
    std::chrono::time_point compute_start_time = std::chrono::high_resolution_clock::now();
    std::vector<std::future<void>> final_results_vector_futures;

    final_results_vector_futures.reserve(num_symbols);

    std::vector<uint8_t> final_result_vector0(num_symbols), final_result_vector1(num_symbols);
    for(int i = 0; i < num_symbols; ++i) {
        final_results_vector_futures.emplace_back(
            thread_pool_.enqueue([&, i] {
                FieldVector d0_reconstructed = reconstruct_field_vector(initial_results_vector0[i].d0, initial_results_vector1[i].d0);
                FieldVector d1_reconstructed = reconstruct_field_vector(initial_results_vector0[i].d1, initial_results_vector1[i].d1);
                FinalResult final_results = comparison_algorithm_.comparison_final(d0_reconstructed, d1_reconstructed);
                final_result_vector0[i] = final_results.b0;
                final_result_vector1[i] = final_results.b1;
            })
        );
    }

    for(auto& future : final_results_vector_futures) {
        future.get();
    }

    computation_duration += std::chrono::high_resolution_clock::now() - compute_start_time;


    // send the final results from two clients
    comm_start_time = std::chrono::high_resolution_clock::now();
    int sent_bytes = send_final_results(client_sock0, final_result_vector0);
    if(sent_bytes == 0) {
        return -1;
    }
    total_bytes_sent_ += sent_bytes;

    sent_bytes = send_final_results(client_sock1, final_result_vector1);
    if(sent_bytes == 0) {
        return -1;
    }
    total_bytes_sent_ += sent_bytes;
    communication_duration += std::chrono::high_resolution_clock::now() - comm_start_time;
    std::cout << "Server : Sent the final results to clients" << std::endl;

    close(listen_sock);
    close(client_sock0);
    close(client_sock1);

    stats.socket_setup_ms = socket_setup_duration.count();
    stats.computation_ms = computation_duration.count();
    stats.communication_ms = communication_duration.count();
    stats.total_ms = std::chrono::duration<double, std::milli>(std::chrono::high_resolution_clock::now() - total_start_time).count();

    return 0;
}