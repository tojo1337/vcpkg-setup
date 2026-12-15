#pragma once

#include <boost/asio.hpp>
#include <string>

class async_tcp_chat
{
private:
    boost::asio::io_context &ctx;
    boost::asio::ip::tcp protocol;
    std::string connection_string;

public:
    async_tcp_chat(boost::asio::io_context &ctx,
                   boost::asio::ip::tcp protocol,
                   std::string connection_string);
    ~async_tcp_chat() = default;
};

inline async_tcp_chat::async_tcp_chat(boost::asio::io_context &context,
                                      boost::asio::ip::tcp protocol,
                                      std::string connection_string)
    : ctx(context), protocol(protocol), connection_string(std::move(connection_string))
{
}