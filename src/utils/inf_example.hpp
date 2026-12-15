#pragma once

#include <iostream>

class iservice
{
public:
    virtual ~iservice() = default;
    virtual void print() = 0;
};

class service : public iservice
{
public:
    service();
    ~service() override;
    void print() override;
};

service::service() {}
service::~service() {}

void service::print()
{
    std::cout << "Hello there" << std::endl;
}