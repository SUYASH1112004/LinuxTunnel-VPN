#ifndef LTP_PROTOCOL_HPP
#define LTP_PROTOCOL_HPP

#include<cstdint>
#include<stdexcept>
#include<vector>

namespace ltp{

    constexpr uint8_t PROTOCOL_VERSION = 1;
    constexpr uint32_t MAGIC = 0x4C545031;
    constexpr std::size_t HEADER_SIZE = 24;


    enum class PacketType : uint8_t {
        HANDSHAKE_INIT = 1,
        HANDSHAKE_RESPONSE = 2,
        DATA = 3,
        KEEPALIVE = 4,
        DISCONNECT = 5
    };

    struct Packet {
        uint8_t version = PROTOCOL_VERSION;
        PacketType type = PacketType :: DATA;
        uint64_t session_id = 0;
        uint64_t sequence_number = 0;
        std :: vector<uint8_t> payload;
    };

    std :: vector<uint8_t> serializePacket(const Packet& packet);

    Packet parsePacket(const uint8_t* data, std::size_t length);

}

#endif