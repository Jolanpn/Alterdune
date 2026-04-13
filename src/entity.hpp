#pragma once
#ifndef ENTITY_HPP
#define ENTITY_HPP

#include "item.hpp"
#include "act.hpp"
#include <string>
#include <vector>
#include <iostream>


enum EntityType {NORMAL, MINIBOSS, BOSS};
#pragma region Entity
class Entity{
    protected:
        std::string name;
        int mHp;
        int cHp;
        int atk;
        int def;

    public:
        Entity(std::string name, int mhp, int atk = 0, int defense = 0);
        virtual ~Entity() = default;

        std::string getName()const;
        int getmHp()const;
        int getAtk()const;
        int getDefense()const;
        int getcHp() const;

        void takeDamage(int x);
        void heal(int x);
};

void print_entity(const Entity& ent);
#pragma endregion


#pragma region Player
class Player : public Entity{
    private:
        int killcount;
        std::vector<Item> inventory; 

    public:
        Player(std::string name, int mHp, int atk, int def, std::vector<Item> inventory);
        ~Player() = default;
        int getKillcount()const;
        void increaseKillcount();

        const std::vector<Item>& getInventory()const;
        void addItem(Item& item);
        void printInventory();
};
#pragma endregion


#pragma region Monster
class Monster : public Entity{
    private:
        int nb_loot;
        int max_mercy;
        int current_mercy;
        EntityType monsterType;
        std::vector<Act> actions;

    public:
        Monster(std::string name, int mHp, int atk ,int def, int max_mercy,int nb_loot, EntityType type, std::vector<Act> actions);
        ~Monster() = default;
        int getCurrentMercy() const;
        int getMaxMercy() const;
        void addMercy(int x);
        int getNbLoot()const;
        EntityType getEntityType()const;
        
        const std::vector<Act>& getActions()const;
        bool mercyValiddity()const;
};
#pragma endregion
#endif //ENTITY_HPP