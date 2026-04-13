#include "item.hpp"
#include <iostream>
#include <string>
using namespace std;

#pragma region Class Item
Item::Item(string name, Effect effect, int stat, int quantity){
    this->name = name;
    this->effect = effect;
    this->stat = stat;
    this->quantity = quantity;
}

Item::~Item()
{
}

string Item::getName()const{
    return name;
}

Effect  Item::getEffect()const{
    return effect;
}

int Item::getStat()const{
    return stat;
}

int Item::getQuantity()const {
    return quantity;
}

void Item::addQuantity(int x){
    quantity += x;
    return;
}

bool Item::isUsable()const{
    return quantity > 0;
}

bool Item::use(){
    if (!isUsable()) return false;
    quantity--;
    return true;
}

#pragma endregion

#pragma region Function
void print_item(const Item& item){
    cout << "\nItem : " << item.getName() << endl;
    cout << "Effect : " << effect_to_string(item.getEffect()) << endl;
    cout << "Value : " << item.getStat() << endl;
    return;
}


string effect_to_string(Effect effect){
    switch(effect){
        case HEAL : return "HEAL";
        case DAMAGE : return "DAMAGE";
        case DEBUFF : return "DEBUFF";
        case BUFF : return "BUFF";
        default : return "NONE";
    }
}

#pragma endregion