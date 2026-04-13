/*#pragma once
#ifndef COMBAT_HPP
#define COMBAT_HPP

#include "entity.hpp"
#include <list>
#include <string>

class combat{
    public:
        void combat_phase(Player& player, Monster& ennemy);
    private:
        int maxMercy = 100;
        std::list<std::string> actions = {"ATTACK", "ACT", "ITEM", "MERCY"};
        std::map<std::string, int> effects;
};

#endif*/