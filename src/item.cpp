#include "item.hpp"
#include <iostream>
#include <string>
using namespace std;

#pragma region Class Item
Item::Item(string name, effects effect, int stat){
    this->name = name;
    this->effect = effect;
    this->stat = stat;
}

Item::~Item()
{
}

#pragma endregion

#pragma region Function
void print_item(const Item& item){
    cout << "Item : " << item.name << endl;
    cout << "Effect : " << effect_to_string(item.effect) << endl;
    cout << "Value : " << item.stat << endl;
    return;
}


string effect_to_string(effects effect){
    switch(effect){
        case HEAL : return "HEAL";
        case DAMAGE : return "DAMAGE";
        case DEBUFF : return "DEBUFF";
        case BUFF : return "BUFF";
        default : return "NONE";
    }
}

#pragma endregion