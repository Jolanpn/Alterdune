#pragma once
#ifndef ACT_HPP
#define ACT_HPP
#include <string>
#include <map>

struct Act{
    std::string name;
    int mercyValue;
    //string message
    //à ajouter après pour éviter des conflits avec les tests unitaires
};

extern std::map<std::string, Act> Act_List;

#endif