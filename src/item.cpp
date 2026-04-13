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
void print_item(Item item){
    cout << "Item : " << item.name << endl;
    cout << "Effect : " << item.effect << endl;
    cout << "Value : " << item.stat << endl;
    return;
}

#pragma endregion