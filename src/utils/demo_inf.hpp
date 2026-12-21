#pragma once

#include <string>
#include <iostream>

class idemo
{
public:
    virtual ~idemo() = default;
    virtual void demo_printer(std::string data) = 0;
};

class demo_inheritor : public idemo
{
public:
    demo_inheritor();
    ~demo_inheritor() override;
    void demo_printer(std::string data) override;
};

demo_inheritor::demo_inheritor() {}
demo_inheritor::~demo_inheritor() {}

void demo_inheritor::demo_printer(std::string data)
{
    std::cout << "Data : " << data << std::endl;
}