#pragma once
#ifndef ITEM_HPP
#define ITEM_HPP
#include <iostream>
#include <string>

enum Effect {HEAL, DAMAGE, BUFF, DEBUFF};

class Item{
    private:
        std::string name;
        Effect effect;
        int stat;
        int quantity;

    public:
        Item(std::string name, Effect effect, int stat, int quantity = 0);

        std::string getName()const;
        Effect getEffect()const;
        int getStat()const;
        int getQuantity()const;

        void addQuantity(int x);
        bool use();
        bool isUsable()const;
        ~Item();
};

void print_item(const Item& item);
std::string effect_to_string(Effect effect);

#endif //ITEM_HPP