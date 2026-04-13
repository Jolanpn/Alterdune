#pragma once
#ifndef ENTITY_HPP
#define ENTITY_HPP

#include "item.hpp"
#include <string>
#include <list>
#include <iostream>
using namespace std;

enum EntityType {NORMAL, MINIBOSS, BOSS};
#pragma region Entity
class Entity{
    protected:
        string name;
        int mHp;
        int cHp;
        int atk;
        int def;

    public:
        Entity(string name, int mhp, int atk, int defense);
        
        string getName()const;
        int getmHp()const;
        int getDefense()const;

        void takeDamage(int x);
        void heal(int x);
};
#pragma endregion


#pragma region Player
class Player : public Entity{
    private:
        int killcount;

    public:
        Player(string name, int mHp, int atk, int def, list<Item> inventory);
        int getKillcount()const;
        void increaseKillcount();
};
#pragma endregion


#pragma region Monster
class Monster : public Entity{
    private:
        int nb_loot;
        int mercy;
        EntityType monsterType;

    public:
        Monster(string name, int mHp, int atk ,int def, int nb_loot);
        int getMercy() const;
        void addMercy(int x);
        int getNbLoot();
};
#pragma endregion
#endif //ENTITY_HPP