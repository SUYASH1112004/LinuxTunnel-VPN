#include "protocol.hpp"

#include <cassert>
#include <iostream>
#include <string>
#include <stdexcept>
#include <vector>

int main()
{
    using namespace ltp;

    Packet original;

    original.version = PROTOCOL_VERSION;
    original.type = PacketType::DATA;
    original.session_id = 123456789;
    original.sequence_number =1;

    std::string message = "Hello From Linux Tunnel";

    original.payload.assign(
        message.begin(),
        message.end()
    );

    std::vector<uint8_t> encoded = serializePacket(original);

    assert(encoded.size() == HEADER_SIZE + message.size());

    Packet decoded = parsePacket(
        encoded.data(),
        encoded.size()
    );

    // Verify the fields.
    assert(decoded.version == original.version);
    assert(decoded.type == original.type);
    assert(decoded.session_id == original.session_id);
    assert(decoded.sequence_number == original.sequence_number);
    assert(decoded.payload == original.payload);

    std::cout << "Packet serialization test passed!\n";

    std::string recovered(
        decoded.payload.begin(),
        decoded.payload.end()
    );

    std::cout << "Recovered message: " << recovered << '\n';

    bool rejected = false;

    try{

        parsePacket(encoded.data(),HEADER_SIZE-1);
    }
    catch (const std::runtime_error&){
        rejected = true;
    }
    
    assert(rejected);

    std::cout << "Malformed packet test passed!\n";

    // Test rejection of a corrupted magic value.
    auto corrupted = encoded;
    corrupted[0] ^= 0xFF;

    rejected = false;

    try {
        parsePacket(corrupted.data(), corrupted.size());
    } catch (const std::runtime_error&) {
        rejected = true;
    }

    assert(rejected);

    std::cout << "Invalid magic test passed!\n";

    return 0;

}