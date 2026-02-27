#include "entity.hpp"
using namespace std;


Entity::Entity(std::string n, int mhp, int defense){
    name = n;
    mHp = mhp;
    cHp = mHp;
    def = defense;
}
std::string Entity::getName()const{
            return name;
}

int Entity::getmHp()const{
    return mHp;
}

int Entity::getDefense()const{
    return def;
}

int Entity::takeDamage(int x){
    cHp -= x;
    if(cHp < 0){
        cHp = 0;
    }
}
int Entity::heal(int x){
    cHp += x;
    if(cHp > mHp){
        cHp = mHp;
    }
    return cHp;
}


Player::Player(std::string name, int mHp, int def, std::list<std::string> items)
    : Entity(name, mHp, def), inventory(items){
    this->killcount = 0;
}
int Player::getKillcount()const{
    return killcount;
}
void Player::increaseKillcount(){
    killcount++;
    return;
}
std::list<std::string>& Player::getInventory(){
    return inventory;
}



Monster::Monster(string name, int mHp, int def,const list<string>& loots)
    : Entity(name, mHp, def), loots(loots){
    this->mercy = 0;
}
//résumé : garantie aucune modification de la liste des loots à l'extérieur et dans la fonction
const list<string>& Monster::getLoots() const{
    return loots;
}
int Monster::getMercy() const{
        return mercy;
}
int Monster::takeMercy(int x){
    mercy += x;
    if(mercy > 100){
        mercy = 100;
    }
    return mercy;
}
