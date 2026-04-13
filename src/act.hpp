#pragma once
#ifndef ACT_HPP
#define ACT_HPP
#include <string>
#include <map>

struct Act{
    std::string name;
    int mercyValue;
};

extern std::map<std::string, Act> Act_List;

void initialize_act(const std::string& filepath);

#endif //ACT_HPP