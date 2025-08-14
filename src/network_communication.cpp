#include "network_communication.hpp"
#include <iostream>
#include <cstring>
#include <algorithm>

#ifndef _WIN32
    #define INVALID_SOCKET -1
    #define SOCKET_ERROR -1
    #define closesocket close
#endif

namespace prime_match {

NetworkCommunication::NetworkCommunication(int party_id, const std::string& ip, int port)
    : party_id_(party_id), ip_(ip), port_(port), server_socket_(INVALID_SOCKET), is_server_(party_id == -1) {
#ifdef _WIN32
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);
#endif
}

NetworkCommunication::~NetworkCommunication() {
    close_connections();
#ifdef _WIN32
    WSACleanup();
#endif
}

bool NetworkCommunication::initialize() {
    if (party_id_ == -1) {  // Server
        return start_server();
    } else {  // Party
        return true;  // Parties connect when needed
    }
}

bool NetworkCommunication::start_server() {
    std::cout << "Starting server on " << ip_ << ":" << port_ << std::endl;
    
    server_socket_ = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket_ == INVALID_SOCKET) {
        std::cerr << "Failed to create server socket" << std::endl;
        return false;
    }
    
    // Set socket options
    int opt = 1;
#ifdef _WIN32
    setsockopt(server_socket_, SOL_SOCKET, SO_REUSEADDR, (char*)&opt, sizeof(opt));
#else
    setsockopt(server_socket_, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
#endif
    
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(ip_.c_str());
    server_addr.sin_port = htons(port_);
    
    if (bind(server_socket_, (struct sockaddr*)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
        std::cerr << "Failed to bind server socket" << std::endl;
        closesocket(server_socket_);
        return false;
    }
    
    if (listen(server_socket_, 2) == SOCKET_ERROR) {  // Listen for 2 parties
        std::cerr << "Failed to listen on server socket" << std::endl;
        closesocket(server_socket_);
        return false;
    }
    
    std::cout << "Server listening on port " << port_ << std::endl;
    return true;
}

bool NetworkCommunication::wait_for_parties() {
    std::cout << "Waiting for parties to connect..." << std::endl;
    
    for (int expected_party = 0; expected_party < 2; expected_party++) {
        struct sockaddr_in client_addr;
#ifdef _WIN32
        int addr_len = sizeof(client_addr);
        SOCKET client_socket = accept(server_socket_, (struct sockaddr*)&client_addr, &addr_len);
#else
        socklen_t addr_len = sizeof(client_addr);
        int client_socket = accept(server_socket_, (struct sockaddr*)&client_addr, &addr_len);
#endif
        
        if (client_socket == INVALID_SOCKET) {
            std::cerr << "Failed to accept connection from party " << expected_party << std::endl;
            return false;
        }
        
        // Receive party ID from client
        std::vector<uint8_t> id_data;
        if (!receive_data(client_socket, id_data) || id_data.size() < sizeof(int)) {
            std::cerr << "Failed to receive party ID" << std::endl;
            closesocket(client_socket);
            return false;
        }
        
        int party_id = *reinterpret_cast<const int*>(id_data.data());
        client_sockets_[party_id] = client_socket;
        
        std::cout << "Party " << party_id << " connected" << std::endl;
    }
    
    return client_sockets_.size() == 2;
}

bool NetworkCommunication::connect_to_server(const std::string& server_ip, int server_port) {
    std::cout << "Connecting to server at " << server_ip << ":" << server_port << std::endl;
    
#ifdef _WIN32
    SOCKET socket_fd = socket(AF_INET, SOCK_STREAM, 0);
#else
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
#endif
    
    if (socket_fd == INVALID_SOCKET) {
        std::cerr << "Failed to create client socket" << std::endl;
        return false;
    }
    
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(server_ip.c_str());
    server_addr.sin_port = htons(server_port);
    
    if (connect(socket_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
        std::cerr << "Failed to connect to server" << std::endl;
        closesocket(socket_fd);
        return false;
    }
    
    // Send party ID to server
    std::vector<uint8_t> id_data(sizeof(int));
    *reinterpret_cast<int*>(id_data.data()) = party_id_;
    if (!send_data(socket_fd, id_data)) {
        std::cerr << "Failed to send party ID to server" << std::endl;
        closesocket(socket_fd);
        return false;
    }
    
    client_sockets_[-1] = socket_fd;  // Store server connection
    std::cout << "Connected to server successfully" << std::endl;
    return true;
}

bool NetworkCommunication::send_result_to_server(const ProtocolExecutor::PartyResult& result) {
    auto it = client_sockets_.find(-1);  // Server connection
    if (it == client_sockets_.end()) {
        std::cerr << "No connection to server" << std::endl;
        return false;
    }
    
    std::vector<uint8_t> serialized_data = serialize_party_result(result);
    return send_data(it->second, serialized_data);
}

bool NetworkCommunication::receive_all_party_results(std::map<int, ProtocolExecutor::PartyResult>& results) {
    results.clear();
    
    for (auto& [party_id, socket_fd] : client_sockets_) {
        std::vector<uint8_t> data;
        if (!receive_data(socket_fd, data)) {
            std::cerr << "Failed to receive data from party " << party_id << std::endl;
            return false;
        }
        
        try {
            results[party_id] = deserialize_party_result(data);
            std::cout << "Received result from party " << party_id << std::endl;
        } catch (const std::exception& e) {
            std::cerr << "Failed to deserialize data from party " << party_id << ": " << e.what() << std::endl;
            return false;
        }
    }
    
    return results.size() == 2;
}

bool NetworkCommunication::send_data(int socket_fd, const std::vector<uint8_t>& data) {
    // Send data length first
    uint32_t data_len = htonl(static_cast<uint32_t>(data.size()));
    if (send(socket_fd, reinterpret_cast<const char*>(&data_len), sizeof(data_len), 0) != sizeof(data_len)) {
        std::cerr << "Failed to send data length" << std::endl;
        return false;
    }
    
    // Send actual data
    size_t total_sent = 0;
    while (total_sent < data.size()) {
        int sent = send(socket_fd, reinterpret_cast<const char*>(data.data() + total_sent), 
                       static_cast<int>(data.size() - total_sent), 0);
        if (sent == SOCKET_ERROR) {
            std::cerr << "Failed to send data" << std::endl;
            return false;
        }
        total_sent += sent;
    }
    
    return true;
}

bool NetworkCommunication::receive_data(int socket_fd, std::vector<uint8_t>& data) {
    // Receive data length first
    uint32_t data_len_network;
    if (recv(socket_fd, reinterpret_cast<char*>(&data_len_network), sizeof(data_len_network), 0) != sizeof(data_len_network)) {
        std::cerr << "Failed to receive data length" << std::endl;
        return false;
    }
    
    uint32_t data_len = ntohl(data_len_network);
    data.resize(data_len);
    
    // Receive actual data
    size_t total_received = 0;
    while (total_received < data_len) {
        int received = recv(socket_fd, reinterpret_cast<char*>(data.data() + total_received), 
                          static_cast<int>(data_len - total_received), 0);
        if (received == SOCKET_ERROR || received == 0) {
            std::cerr << "Failed to receive data" << std::endl;
            return false;
        }
        total_received += received;
    }
    
    return true;
}

std::vector<uint8_t> NetworkCommunication::serialize_party_result(const ProtocolExecutor::PartyResult& result) {
    std::vector<uint8_t> data;
    
    // Serialize party_id
    data.resize(sizeof(int));
    *reinterpret_cast<int*>(data.data()) = result.party_id;
    
    // Serialize my_shares_s0
    size_t s0_size = result.my_shares_s0.size();
    size_t current_pos = data.size();
    data.resize(current_pos + sizeof(size_t));
    *reinterpret_cast<size_t*>(data.data() + current_pos) = s0_size;
    
    for (const auto& share : result.my_shares_s0) {
        current_pos = data.size();
        data.resize(current_pos + sizeof(FieldElement));
        *reinterpret_cast<FieldElement*>(data.data() + current_pos) = share;
    }
    
    // Serialize my_shares_s1
    size_t s1_size = result.my_shares_s1.size();
    current_pos = data.size();
    data.resize(current_pos + sizeof(size_t));
    *reinterpret_cast<size_t*>(data.data() + current_pos) = s1_size;
    
    for (const auto& share : result.my_shares_s1) {
        current_pos = data.size();
        data.resize(current_pos + sizeof(FieldElement));
        *reinterpret_cast<FieldElement*>(data.data() + current_pos) = share;
    }
    
    return data;
}

ProtocolExecutor::PartyResult NetworkCommunication::deserialize_party_result(const std::vector<uint8_t>& data) {
    if (data.size() < sizeof(int)) {
        throw std::runtime_error("Invalid serialized data size");
    }
    
    ProtocolExecutor::PartyResult result;
    size_t pos = 0;
    
    // Deserialize party_id
    result.party_id = *reinterpret_cast<const int*>(data.data() + pos);
    pos += sizeof(int);
    
    // Deserialize my_shares_s0
    if (pos + sizeof(size_t) > data.size()) {
        throw std::runtime_error("Invalid s0 size data");
    }
    size_t s0_size = *reinterpret_cast<const size_t*>(data.data() + pos);
    pos += sizeof(size_t);
    
    result.my_shares_s0.resize(s0_size);
    for (size_t i = 0; i < s0_size; ++i) {
        if (pos + sizeof(FieldElement) > data.size()) {
            throw std::runtime_error("Invalid s0 share data");
        }
        result.my_shares_s0[i] = *reinterpret_cast<const FieldElement*>(data.data() + pos);
        pos += sizeof(FieldElement);
    }
    
    // Deserialize my_shares_s1
    if (pos + sizeof(size_t) > data.size()) {
        throw std::runtime_error("Invalid s1 size data");
    }
    size_t s1_size = *reinterpret_cast<const size_t*>(data.data() + pos);
    pos += sizeof(size_t);
    
    result.my_shares_s1.resize(s1_size);
    for (size_t i = 0; i < s1_size; ++i) {
        if (pos + sizeof(FieldElement) > data.size()) {
            throw std::runtime_error("Invalid s1 share data");
        }
        result.my_shares_s1[i] = *reinterpret_cast<const FieldElement*>(data.data() + pos);
        pos += sizeof(FieldElement);
    }
    
    return result;
}

void NetworkCommunication::close_connections() {
    for (auto& [party_id, socket_fd] : client_sockets_) {
        closesocket(socket_fd);
    }
    client_sockets_.clear();
    
    if (server_socket_ != INVALID_SOCKET) {
        closesocket(server_socket_);
        server_socket_ = INVALID_SOCKET;
    }
}

} // namespace prime_match