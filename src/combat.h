#pragma once
#ifndef COMBAT_H
#define COMBAT_H

#include "entity.h"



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
        void monsterTurn();


        int getNb_turn()const;
        Player* getPlayer();
        Monster* getMonster();
        float getMultiplicator();
        void setMultiplicator(float x); //si on ajoute 20%, x = 0.2 (sinon ce sera beaucoup trop puissant)
};

#endif