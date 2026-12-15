#pragma once

#include <iostream>
#include <boost/asio.hpp>

class demo_async
{
private:
    boost::asio::io_context &ctx_;

public:
    explicit demo_async(boost::asio::io_context &context);
    ~demo_async();
    void timer_fn(int wait_for);
    void print(const boost::system::error_code &err);
    void async_runner();
};

demo_async::demo_async(boost::asio::io_context &context) : ctx_(context) {}
demo_async::~demo_async() {}

void demo_async::timer_fn(int wait_for)
{
    auto timer = std::make_shared<boost::asio::steady_timer>(
        ctx_, boost::asio::chrono::seconds(wait_for));
    timer->async_wait([this, timer](const boost::system::error_code &err)
                      { this->print(err); });
}
void demo_async::print(const boost::system::error_code &err)
{
    if (err)
    {
        std::cerr << err << std::endl;
        return;
    }
    std::cout << "End of delay" << std::endl;
}
void demo_async::async_runner()
{
    std::cout << "Running the async timer for 5 seconds" << std::endl;
    this->ctx_.run();
}