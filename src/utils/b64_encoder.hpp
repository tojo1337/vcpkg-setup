#pragma once

#include <string>
#include <cryptopp/base64.h>
#include <cryptopp/filters.h>

class b64_encoder
{
public:
    b64_encoder();
    ~b64_encoder();
    std::string encode(const std::string &plain_text, bool insert_line_breaks = false);
    std::string decode(const std::string &cipher_text);
};

b64_encoder::b64_encoder() {}
b64_encoder::~b64_encoder() {}

std::string b64_encoder::encode(const std::string &plain_text, bool insert_line_breaks)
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

std::string b64_encoder::decode(const std::string &cipher_text)
{
    std::string decoded;
    CryptoPP::Base64Decoder decoder(new CryptoPP::StringSink(decoded));
    decoder.Put(
        reinterpret_cast<const CryptoPP::byte *>(cipher_text.data()),
        cipher_text.size());
    decoder.MessageEnd();
    return decoded;
}