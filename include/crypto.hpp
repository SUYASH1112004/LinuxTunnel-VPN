#ifndef LTP_CRYPTO_HPP
#define LTP_CRYPTO_HPP

#include <sodium.h>

#include <cstdint>
#include <vector>


namespace ltp {

    constexpr std::size_t KEY_SIZE =
    crypto_aead_chacha20poly1305_ietf_KEYBYTES;

    constexpr std::size_t NONCE_SIZE =
    crypto_aead_chacha20poly1305_ietf_NPUBBYTES;

    std::vector<uint8_t> encryptMessage(
    const std::vector<uint8_t>& plaintext,
    const uint8_t* key,
    uint64_t session_id,
    uint64_t sequence_number
    );


    std::vector<uint8_t> decryptMessage(
        const std::vector<uint8_t>& ciphertext,
        const uint8_t* key,
        uint64_t session_id,
        uint64_t sequence_number
    );

}

#endif