#include "entity.hpp"
#include <string>
#include <list>
#include <iostream>
using namespace std;

#pragma region Class Entity
Entity::Entity(string name, int mhp, int atk, int defense){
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

void Entity::setAtk(int x){
    atk += x;
    return;
}

void Entity::setDefense(int x){
    def += x;
    return;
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

bool Entity::isDead()const{
    if(cHp == 0){return true;}
    else{return false;}
}

#pragma endregion

#pragma region Class Player
Player::Player(string name, int mHp, int atk, int def, vector<Item> inventory) : Entity(name, mHp, atk, def){
    this->killcount = 0;
}
int Player::getKillcount()const{
    return killcount;
}

void Player::increaseKillcount(){
    killcount++;
    return;
}

vector<Item>& Player::getInventory(){
    return inventory;
}

void Player::addItem(Item& item){
    for(auto& i : inventory){
        if(i.getName() == item.getName()){
            item.addQuantity(1);
            return;
        }
    }
    inventory.push_back(item);
}

void Player::printInventory(){
    cout << "Inventaire de " << getName() << " :\n" <<endl;
    for(const auto& item : inventory){
        print_item(item);
    }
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

int Monster::getMaxMercy() const{
    return max_mercy;
}

int Monster::getNbLoot()const{
    return nb_loot;
}


void Monster::addMercy(int x){
    current_mercy += x;
    if(current_mercy > max_mercy){
        current_mercy = max_mercy;
    }
    return;
}

bool Monster::mercyValiddity()const{
    if(current_mercy >= max_mercy) return true;
    else{
        return false;
    }
}

#pragma endregion

#pragma region Entity
Boss::Boss(string name, int mHp, int atk ,int def, int max_mercy,int nb_loot) : Monster(name, mHp, atk, def, max_mercy, nb_loot){
    //à completer demain
}
#pragma endregion


#pragma region function

void print_entity(const Entity& ent){ //à changer pour envoyer une liste de string pour faire une bonne interface
    cout << "\nName: " << ent.getName() << endl;
    cout << "Max HP: " << ent.getmHp() << endl;
    cout << "Current HP: " << ent.getcHp() << endl;
    cout << "Attack: " << ent.getAtk() << endl;
    cout << "Defence: " << ent.getDefense() << endl;
}


#pragma endregion