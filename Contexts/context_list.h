#pragma once

#include "initializable.h"

struct ContextOptionA : public Initializable
{
    Foo& a;
    Bar& b;
    Baz& c;

    void init() override
    {
        a.init();
        b.init();
        c.init();
    }
};



struct ContextOptionB : public Initializable
{
    Foo& a;
    Bar& b;
    Baz& c;

    void init() override
    {
        std::apply([](auto&... obj) {
            (obj.init(), ...);
        }, init_list());
    }
    
    private:
        auto init_list()
        {
            return std::tie(a, b, c);
        }

};