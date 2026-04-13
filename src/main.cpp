#include <iostream>
#include <string>
#include <vector>
#include <cassert> //note : pour les fonctions asserts
#include "item.hpp"
#include "entity.hpp"
using namespace std;

#pragma region function unit test

void init_item_print(){
    Item tmp = Item("test", HEAL, 10, 3);
    print_item(tmp);
    assert(tmp.getName() == "test");
    assert(effect_to_string(tmp.getEffect()) == "HEAL");
    assert(tmp.getStat()== 10);
    assert(tmp.getQuantity()== 3);
    bool used = tmp.use();
    assert(used == true);
    assert(tmp.getQuantity()== 2);
    cout << "Item test passed\n" << endl;
    return;
}

void test_entity(){
    //test Entitye
    Entity e("knight", 100, 10, 5);
    print_entity(e);

    assert(e.getName() == "knight");
    assert(e.getmHp() == 100);
    assert(e.getDefense() == 5);

    e.takeDamage(30);
    assert(e.getcHp() == 70);

    e.heal(20);
    assert(e.getcHp() == 90);

    cout << "Entity test passed\n" << endl;


    //test Player
    vector<Item> inventory;
    Player p("Hero", 150, 20, 10, inventory);

    print_entity(p);

    assert(p.getName() == "Hero");
    assert(p.getKillcount() == 0);

    p.increaseKillcount();
    assert(p.getKillcount() == 1);

    cout << "Player test passed\n" << endl;


    //test Monster
    Monster m("Dragon", 300, 40, 20, 100, 3);

    print_entity(m);

    assert(m.getName() == "Dragon");
    assert(m.getNbLoot() == 3);

    m.addMercy(10);
    assert(m.getCurrentMercy() == 10);

    cout << "Monster test passed\n" << endl;
    return;
}

#pragma endregion

void unit_test(){
    cout << "Choose which unit test to validate : " << endl;
    int choice;
    cin >> choice;
    switch(choice){
        case 1 : 
            init_item_print();
            break;
        case 2:
            test_entity();
            break;
        default : return;
    }
    return;
}

int main(){
    unit_test();
    return 0;
}