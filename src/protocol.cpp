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

        



    }
}