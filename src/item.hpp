#pragma once
#ifndef ITEM_HPP
#define ITEM_HPP
#include <iostream>
#include <string>
using namespace std;

enum effects {HEAL, DAMAGE, BUFF, DEBUFF};

class Item{
    public:
        string name;
        effects effect;
        int stat;
        
        Item(string name, effects effect, int stat);

        ~Item();
};

void print_item(Item item);

#endif //ITEM_HPP