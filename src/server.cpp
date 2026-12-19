#include "protocol.hpp"

#include<arpa/inet.h>
#include<sys/socket.h>
#include<unistd.h>

#include<cerrno>
#include <cstring>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

int main(){
    using namespace ltp;
    
    constexpr uint16_t PORT = 5555;
    constexpr std::size_t MAX_PACKET_SIZE = 65507;
    
    //Create a udp socket
    int server_fd = socket(
        AF_INET,
        SOCK_DGRAM,
        0
    );

    if(server_fd < 0)
    {
        std::cerr << "Socket creation failed: "
                  << std::strerror(errno) << '\n';
        return 1;
    }

    sockaddr_in server_address{};

    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = htonl(INADDR_ANY);
    server_address.sin_port = htons(PORT);

    if (bind(
            server_fd,
            reinterpret_cast<sockaddr*>(&server_address),
            sizeof(server_address)
        ) < 0) {

        std::cerr << "Bind failed: "
                  << std::strerror(errno) << '\n';

        close(server_fd);
        return 1;
    }

    std::cout << "LTP UDP server listening on port "
              << PORT << '\n';

    std::vector<uint8_t> buffer(MAX_PACKET_SIZE);

    while(true)
    {
        sockaddr_in client_address{};

        socklen_t client_length = sizeof(client_address);

        ssize_t received = recvfrom(
            server_fd,
            buffer.data(),
            buffer.size(),
            0,
            reinterpret_cast<sockaddr*>(&client_address),
            &client_length
        );

        if (received < 0) {
            std::cerr << "Receive failed: "
                      << std::strerror(errno) << '\n';
            continue;   
        }

        char client_ip[INET_ADDRSTRLEN]{};

        inet_ntop(
            AF_INET,
            &client_address.sin_addr,
            client_ip,
            sizeof(client_ip)
        );

        try {
            Packet packet = parsePacket(
                buffer.data(),
                static_cast<std::size_t>(received)
            );

            std::string message(
                packet.payload.begin(),
                packet.payload.end()
            );

            std::cout
                << "\nReceived LTP packet\n"
                << "Client IP: " << client_ip << '\n'
                << "Session ID: " << packet.session_id << '\n'
                << "Sequence: " << packet.sequence_number << '\n'
                << "Payload: " << message << '\n';

        } catch (const std::exception& ex) {
            std::cerr << "Rejected packet: "
                      << ex.what() << '\n';
        }
    }

    close(server_fd);
    return 0;

}