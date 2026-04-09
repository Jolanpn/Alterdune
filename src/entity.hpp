#pragma once
#ifndef ENTITY_H
#define ENTITY_H
#include <string>
#include <list>
#include <iostream>

//TEST AAAAAAA
class Entity
{
public:
    Entity(std::string n, int mhp, int defense);
    std::string getName()const;
    int getmHp()const;
    int getDefense()const;
    int takeDamage(int x);
    int heal(int x);

private:
    std::string name;
    int mHp;
    int cHp;
    int def;
};


class Player : public Entity{
    public:
        Player(std::string name, int mHp, int def, std::list<std::string> items);
        int getKillcount()const;
        void increaseKillcount();
        std::list<std::string>& getInventory();
        private:
        int killcount;
        std::list<std::string> inventory;
};

class Monster : public Entity{
    public:
        Monster(std::string name, int mHp, int def,const std::list<std::string>& loots);
        const std::list<std::string>& getLoots()const;
        int Monster::getMercy() const;
        int Monster::takeMercy(int x);
    private:
        std::list<std::string> loots;
        int mercy;
};

#endif ENTITY_H
