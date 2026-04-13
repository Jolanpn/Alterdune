#include "entity.hpp"
#include <string>
#include <list>
#include <iostream>

#pragma region Class Entity
Entity::Entity(string name, int mhp, int atk = 0, int defense){
    this->name = name;
    this->mHp = mhp;
    this->cHp = mHp;
    this->atk = atk;
    this->def = defense;
}
string Entity::getName()const{
    return name;
}

int Entity::getmHp()const{
    return mHp;
}

int Entity::getDefense()const{
    return def;
}

void Entity::takeDamage(int x){
    cHp -= x;
    if(cHp < 0){
        cHp = 0;
    }
    return;
}

void Entity::heal(int x){
    cHp += x;
    if(cHp > mHp){
        cHp = mHp;
    }
    return;
}
#pragma endregion

#pragma region Class Player
Player::Player(string name, int mHp, int atk, int def, list<Item> inventory) : Entity(name, mHp, def, atk){
            this->killcount = 0;
        }
int Player::getKillcount()const{
    return killcount;
}

void Player::increaseKillcount(){
    killcount++;
    return;
}

#pragma endregion

#pragma region Class Monster
Monster::Monster(string name, int mHp, int atk ,int def, int nb_loot) : Entity(name, mHp, atk, def){
    this->mercy = 0;
    this->nb_loot = nb_loot;
}

int Monster::getMercy() const{
    return mercy;
}

int Monster::getNbLoot(){
    return nb_loot;
}

void Monster::addMercy(int x){
    mercy += x;
    if(mercy > 100){
        mercy = 100;
    }
    return;
}

#pragma endregion