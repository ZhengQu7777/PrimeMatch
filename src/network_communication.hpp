#pragma once

#include <string>
#include <vector>
#include <memory>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <map>
#include "common_types.hpp"
#include "protocol_executor.hpp"

#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
#else
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <unistd.h>
#endif

namespace prime_match {

// Network message types
enum class MessageType : uint8_t {
    SHARE_DATA = 1,
    SHARE_RESPONSE = 2,
    ERROR = 3
};

// Message structure for network communication
struct NetworkMessage {
    MessageType type;
    int sender_party_id;
    std::vector<uint8_t> data;
    
    std::vector<uint8_t> serialize() const;
    static NetworkMessage deserialize(const std::vector<uint8_t>& data);
};

// Network communication manager
class NetworkCommunication {
public:
    NetworkCommunication(int party_id, const std::string& ip = "127.0.0.1", int port = 8080);
    ~NetworkCommunication();
    
    // Initialize network (start server or connect to peers)
    bool initialize();
    
    // Send party computation result to another party
    bool send_party_result(int target_party_id, const ProtocolExecutor::PartyResult& result);
    
    // Receive party computation result from another party
    bool receive_party_result(int from_party_id, ProtocolExecutor::PartyResult& result);
    
    // Server functions
    bool start_server();
    bool wait_for_parties();
    bool receive_all_party_results(std::map<int, ProtocolExecutor::PartyResult>& results);
    
    // Client functions
    bool connect_to_server(const std::string& server_ip, int server_port);
    bool send_result_to_server(const ProtocolExecutor::PartyResult& result);
    
    // Cleanup
    void close_connections();
    
private:
    int party_id_;
    std::string ip_;
    int port_;
    
#ifdef _WIN32
    SOCKET server_socket_;
    std::map<int, SOCKET> client_sockets_;
#else
    int server_socket_;
    std::map<int, int> client_sockets_;
#endif
    
    bool is_server_;
    std::mutex connection_mutex_;
    std::condition_variable connection_cv_;
    
    // Helper functions
    bool send_data(int socket_fd, const std::vector<uint8_t>& data);
    bool receive_data(int socket_fd, std::vector<uint8_t>& data);
    std::vector<uint8_t> serialize_party_result(const ProtocolExecutor::PartyResult& result);
    ProtocolExecutor::PartyResult deserialize_party_result(const std::vector<uint8_t>& data);
};

} // namespace prime_match