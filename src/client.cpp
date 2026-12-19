#include "protocol.hpp"

#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cerrno>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char* argv[]) {

    using namespace ltp;

    const char* server_ip = 
    argc >= 2 ? argv[1] : "127.0.0.1";

    const char* message =
    argc >= 3 ? argv[2] : "Hello from LinuxTunnel";

    constexpr uint16_t PORT = 5555;

    int client_fd = socket(
        AF_INET,
        SOCK_DGRAM,
        0
    );

    if (client_fd < 0) {
        std::cerr << "Socket creation failed: "
                  << std::strerror(errno) << '\n';
        return 1;
    }

    sockaddr_in server_address{};

    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);

     if (inet_pton(
            AF_INET,
            server_ip,
            &server_address.sin_addr
        ) != 1) {

        std::cerr << "Invalid IPv4 address\n";
        close(client_fd);
        return 1;
    }


    Packet packet;

    packet.version = PROTOCOL_VERSION;
    packet.type = PacketType::DATA;
    packet.session_id = 0;
    packet.sequence_number = 1;

    packet.payload.assign(
        message,
        message + std::strlen(message)
    );

    std::vector<uint8_t> encoded;

    try {
        encoded = serializePacket(packet);
    } catch (const std::exception& ex) {
        std::cerr << "Serialization failed: "
                  << ex.what() << '\n';

        close(client_fd);
        return 1;
    }

     ssize_t sent = sendto(
        client_fd,
        encoded.data(),
        encoded.size(),
        0,
        reinterpret_cast<sockaddr*>(&server_address),
        sizeof(server_address)
    );

     if (sent < 0 ||
        static_cast<std::size_t>(sent) != encoded.size()) {

        std::cerr << "Failed to send complete datagram: "
                  << std::strerror(errno) << '\n';

        close(client_fd);
        return 1;
    }

    std::cout
        << "LTP packet sent successfully\n"
        << "Server: " << server_ip << ':' << PORT << '\n'
        << "Payload: " << message << '\n';

    close(client_fd);
    return 0;


}