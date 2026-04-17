#pragma once
#ifndef COMBAT_HPP
#define COMBAT_HPP

#include "entity.hpp"



class Combat{
    private:
        int nb_turn;
        Player* player;
        Monster* monster;
        float multiplicator;

    public:
        Combat(Player* player, Monster* monster, float multiplicator = 1);
        void combat_phase();
        void fight();

        int getNb_turn()const;
        Player* getPlayer();
        Monster getMonster();
        int getNb_turn();
        float getMultiplicator();
        void setMultiplicator(float x); //si on ajoute 20%, x = 0.2 (sinon ce sera beaucoup trop puissant)
};

#endif