#pragma once

#include <string>
#include <cryptopp/base64.h>
#include <cryptopp/filters.h>

namespace b64_encoder
{

    inline std::string encode(const std::string &plain_text, bool insert_line_breaks = false)
    {
        std::string encoded;
        CryptoPP::Base64Encoder encoder(
            new CryptoPP::StringSink(encoded),
            insert_line_breaks);
        encoder.Put(
            reinterpret_cast<const CryptoPP::byte *>(plain_text.data()),
            plain_text.size());
        encoder.MessageEnd();
        return encoded;
    }

    inline std::string decode(const std::string &cipher_text)
    {
        std::string decoded;
        CryptoPP::Base64Decoder decoder(new CryptoPP::StringSink(decoded));
        decoder.Put(
            reinterpret_cast<const CryptoPP::byte *>(cipher_text.data()),
            cipher_text.size());
        decoder.MessageEnd();
        return decoded;
    }

}