#include <iostream>
#include <string>
#include <list>
#include "item.hpp"
using namespace std;

#pragma region Fonction test

void init_item(){
    string name = "test";
    Item tmp = Item(name, HEAL, 10);
    print_item(tmp);
    return;
}
#pragma endregion


int main(){
    cout << "test compilation" << endl;
    init_item();
    return 0;
}