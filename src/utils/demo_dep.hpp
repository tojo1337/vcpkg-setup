#pragma once

#include <boost/di.hpp>

namespace di = boost::di;

struct a_val
{
};
struct b_val
{
};

class demo_dep
{
private:
    int a_, b_;

public:
    BOOST_DI_INJECT(demo_dep, (named = a_val{}) int val1, (named = b_val{}) int val2);
    ~demo_dep();
    void print_vals()
    {
        std::cout << "a : " << a_ << " b : " << b_ << std::endl;
    }
};

demo_dep::demo_dep(int val1, int val2) : a_(val1), b_(val2)
{
}

demo_dep::~demo_dep()
{
}