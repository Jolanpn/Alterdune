#include "entity.hpp"
#include <string>
#include <list>
#include <iostream>
using namespace std;

#pragma region Class Entity
Entity::Entity(string name, int mhp, int atk = 0, int defense = 0){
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

int Entity::getcHp() const{
    return cHp;
}

int Entity::getAtk()const{
    return atk;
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
Player::Player(string name, int mHp, int atk, int def, vector<Item> inventory) : Entity(name, mHp, def, atk){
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
Monster::Monster(string name, int mHp, int atk ,int def, int maxMercy, int nb_loot) : Entity(name, mHp, atk, def){
    this->current_mercy = 0;
    this->max_mercy = maxMercy;
    this->nb_loot = nb_loot;
}

int Monster::getCurrentMercy() const{
    return current_mercy;
}

int Monster::getNbLoot(){
    return nb_loot;
}

void Monster::addMercy(int x){
    current_mercy += x;
    if(current_mercy > max_mercy){
        current_mercy = max_mercy;
    }
    return;
}

#pragma endregion

#pragma region function

void print_entity(const Entity& ent){
    cout << "Name: " << ent.getName() << endl;
    cout << "Max HP: " << ent.getmHp() << endl;
    cout << "Current HP: " << ent.getcHp() << endl;
    cout << "Attack: " << ent.getAtk() << endl;
    cout << "Defence: " << ent.getDefense() << endl;
}


#pragma endregion