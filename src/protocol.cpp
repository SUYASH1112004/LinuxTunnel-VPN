#include "protocol.hpp"

#include <algorithm>
#include <limits>

namespace ltp
{
    namespace{

        void writeU16(std::vector<uint8_t>& out, uint16_t value)
        {
            out.push_back(static_cast<uint8_t>(value >> 8));
            out.push_back(static_cast<uint8_t>(value));
        }

        void writeU32(std::vector<uint8_t>& out, uint32_t value)
        {
            out.push_back(static_cast<uint8_t>(value >> 24));
            out.push_back(static_cast<uint8_t>(value >> 16));
            out.push_back(static_cast<uint8_t>(value >> 8));
            out.push_back(static_cast<uint8_t>(value));
        }

        void writeU64(std::vector<uint8_t>& out, uint64_t value)
        {
            for(int shift = 56; shift >= 0;shift -= 8 )
            {
                out.push_back(
                    static_cast<uint8_t>(value>> shift)
                );
            }
        }

        uint16_t readU16(const uint8_t* data)
        {   
            return (static_cast<uint16_t>(data[0])<<8) |
                    static_cast<uint16_t>(data[1]);
        }

        uint32_t readU32(const uint8_t* data) {
        return (static_cast<uint32_t>(data[0]) << 24) |
            (static_cast<uint32_t>(data[1]) << 16) |
            (static_cast<uint32_t>(data[2]) << 8) |
            static_cast<uint32_t>(data[3]);
        }

        uint64_t readU64 (const uint8_t* data)
        {
            uint64_t result = 0;
            
            for(int i=0;i<8;++i)
            {   
            
                result = (result << 8) | data[i];

            }

            return result;
        }

    }

    std::vector<uint8_t> serializePacket(const Packet& packet)
    {
        if(packet.version != PROTOCOL_VERSION)
        {
            throw std::runtime_error("Unsupported protocol version");
        }

        if(packet.payload.size() > std::numeric_limits<uint16_t>::max())
        {
            throw std::runtime_error("Payload is too large");
        }

        std::vector<uint8_t> out;
        out.reserve(HEADER_SIZE + packet.payload.size());

        writeU32(out,MAGIC);
        out.push_back(packet.version);
        out.push_back(static_cast<uint8_t>(packet.type));
        writeU64(out,packet.session_id);
        writeU64(out,packet.sequence_number);

        writeU16(out,
        static_cast<uint16_t>(packet.payload.size()));

        out.insert(
        out.end(),
        packet.payload.begin(),
        packet.payload.end()
    );

    return out;
    }


    Packet parsePacket(const uint8_t* data,std::size_t length)
    {

        if (data == nullptr || length < HEADER_SIZE) {
            throw std::runtime_error("Packet header is incomplete");
        }

        if (readU32(data) != MAGIC) {
            throw std::runtime_error("Invalid protocol magic");
        }

        if (data[4] != PROTOCOL_VERSION) {
            throw std::runtime_error("Unsupported protocol version");
        }

        uint8_t raw_type = data[5];

        switch (raw_type)
        {
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                break;

            default:
                throw std::runtime_error("Unknown packet type");
        }

        uint16_t payload_length = readU16(data + 22);

        if (length != HEADER_SIZE + payload_length) {
            throw std::runtime_error("Invalid packet length");
        }

        Packet packet;

        packet.version = data[4];
        packet.type = static_cast<PacketType>(raw_type);
        packet.session_id = readU64(data + 6);
        packet.sequence_number = readU64(data + 14);

        packet.payload.assign(
            data + HEADER_SIZE,
            data + length
        );

        return packet;
    }
}