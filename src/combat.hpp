#pragma once
#ifndef COMBAT_HPP
#define COMBAT_HPP

#include "entity.hpp"


class Combat{
    private:
        int nb_turn;
        Player player;
        Monster monster;

    public:
        Combat(Player& player, Monster& monster, int nb_turn = 0);
        void combat_phase();
        int getNb_turn()const;
};
#endif // COMBAT_HPP