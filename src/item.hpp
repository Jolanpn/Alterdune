#pragma once
#ifndef ITEM_HPP
#define ITEM_HPP
#include <iostream>
#include <string>

enum effects {HEAL, DAMAGE, BUFF, DEBUFF};

class Item{
    public:
        std::string name;
        effects effect;
        int stat;
        
        Item(std::string name, effects effect, int stat);

        ~Item();
};

void print_item(const Item& item);
std::string effect_to_string(effects effect);

#endif //ITEM_HPP