#pragma once
#ifndef ENTITY_H
#define ENTITY_H

#include "item.h"
#include "act.h"
#include <string>
#include <vector>
#include <iostream>


enum EntityType {PLAYER, NORMAL, MINIBOSS, BOSS};
#pragma region Entity
class Entity{
    protected:
        std::string name;
        int mHp;
        int cHp;
        int atk;
        int def;

    public:
        Entity(const std::string& name, int mhp, int atk = 0, int defense = 0);
        virtual ~Entity() = default;

        virtual EntityType getEntityType() const = 0;

        std::string getName()const;
        int getmHp()const;
        int getAtk()const;
        int getDefense()const;
        int getcHp() const;

        void setAtk(int x);
        void setDefense(int x);
        void takeDamage(int x);
        void heal(int x);
        bool isDead()const;
};

void print_entity(const Entity& ent);
#pragma endregion


#pragma region Player
class Player : public Entity{
    private:
        int killcount;
        std::vector<Item> inventory; 

    public:
        Player(const std::string& name, int mHp, int atk, int def, std::vector<Item> inventory);
        ~Player() = default;
        EntityType getEntityType() const override;

        int getKillcount()const;
        void increaseKillcount();
        std::vector<Item>& getInventory();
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


    public:
        Monster(const std::string& name, int mHp, int atk ,int def, int max_mercy,int nb_loot);
        ~Monster() = default;
        int getCurrentMercy() const;
        int getMaxMercy() const;
        void addMercy(int x);
        int getNbLoot()const;

        bool mercyValiddity()const;

        virtual const std::vector<Act>& getActions() const = 0;
        virtual void addAction(const Act& act) = 0;
};
#pragma endregion

#pragma region Monster Type

class Boss : public Monster{
    private:
        std::vector<Act> actions;

    public:
        Boss(const std::string& name, int mHp, int atk ,int def, int max_mercy,int nb_loot, std::vector<Act> list);
        const std::vector<Act>& getActions() const override;
        EntityType getEntityType() const override;
        void addAction(const Act& act) override;
};

class MiniBoss : public Monster{
    private:
        std::vector<Act> actions;

    public:
        MiniBoss(const std::string& name, int mHp, int atk ,int def, int max_mercy,int nb_loot, std::vector<Act> list);
        const std::vector<Act>& getActions() const override;
        EntityType getEntityType() const override;
        void addAction(const Act& act) override;
};

class Normal : public Monster{
    private:
        std::vector<Act> actions;

    public:
        Normal(const std::string& name, int mHp, int atk ,int def, int max_mercy,int nb_loot, std::vector<Act> list);
        const std::vector<Act>& getActions() const override;
        EntityType getEntityType() const override;
        void addAction(const Act& act) override;
};

#pragma endregion
#endif