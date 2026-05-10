#pragma once
#ifndef ACT_HPP
#define ACT_HPP
#include <string>
#include <map>

struct Act{
    std::string name;
    int mercyValue;
    std::string message;
};

extern std::map<std::string, Act> Act_List;

#endif