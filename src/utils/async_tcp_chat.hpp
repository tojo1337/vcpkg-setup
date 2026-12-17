#pragma once

#include <string>
#include <memory>
#include <iostream>
#include <atomic>

class async_tcp_chat
{
private:
    boost::asio::io_context &ctx;
    std::shared_ptr<boost::asio::ip::tcp::socket> soc_connector;

public:
    async_tcp_chat(boost::asio::io_context &ctx);
    ~async_tcp_chat() = default;
    void connect(std::string host, std::string port);
    void chat_with_server();
    void chat_listener();
    void threaded_runner();
    void chat__app_runner();
};

async_tcp_chat::async_tcp_chat(boost::asio::io_context &context)
    : ctx(context)
{
}

void async_tcp_chat::connect(std::string host, std::string port)
{
    boost::asio::ip::tcp::resolver resolver(ctx);
    boost::asio::ip::tcp::resolver::results_type endpoints =
        resolver.resolve(host, port);
    soc_connector = std::make_shared<boost::asio::ip::tcp::socket>(ctx);
    boost::asio::connect(*soc_connector, endpoints);
}

void async_tcp_chat::chat_with_server()
{
    try
    {

        const std::string exit_code = "/exit";
        std::cout << "Entering the chat client" << std::endl;
        std::cout << "Enter /exit to quit" << std::endl;
        while (1)
        {
            std::string data;
            std::getline(std::cin, data);
            if (data.compare(0, exit_code.size(), exit_code) == 0)
            {
                std::cout << "Bye!!!" << std::endl;
                break;
            }
            else
            {
                this->soc_connector->write_some(boost::asio::buffer(data + '\n'));
            }
        }
    }
    catch (std::exception &err)
    {
        throw err;
    }
}

void async_tcp_chat::chat_listener()
{
    try
    {
        while (1)
        {
            std::vector<char> dyn_buffer(1024);
            boost::system::error_code error;
            size_t len = soc_connector->read_some(boost::asio::buffer(dyn_buffer), error);
            if (error == boost::asio::error::eof ||
                error == boost::asio::error::operation_aborted)
            {
                break;
            }

            if (error)
            {
                throw boost::system::system_error(error);
            }

            if (len > 0)
            {
                std::string data(dyn_buffer.data(), len);
                std::cout << "Received from server : " << data << std::endl;
            }
        }
    }
    catch (std::exception &err)
    {
        throw err;
    }
}

void async_tcp_chat::threaded_runner()
{
    std::exception_ptr writer_err = nullptr;
    std::exception_ptr listener_err = nullptr;

    std::thread writer_thread([this, &writer_err]()
                              {
        try
        {
            chat_with_server();
        }
        catch (...)
        {
            writer_err = std::current_exception();
        } });

    std::thread listener_thread([this, &listener_err]()
                                {
        try
        {
            chat_listener();
        }
        catch (...)
        {
            listener_err = std::current_exception();
        } });

    writer_thread.join();

    boost::system::error_code ignored_ec;
    if (soc_connector && soc_connector->is_open())
    {
        soc_connector->close(ignored_ec);
    }

    listener_thread.join();

    if (writer_err)
    {
        std::rethrow_exception(writer_err);
    }
    if (listener_err)
    {
        std::rethrow_exception(listener_err);
    }
}

void async_tcp_chat::chat__app_runner()
{
    try
    {
        this->threaded_runner();
    }
    catch (std::exception &err)
    {
        throw err;
    }
}