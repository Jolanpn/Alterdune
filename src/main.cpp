#include <iostream>
#include <string>
#include <vector>
#include <cassert> //note : pour les fonctions assert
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
    vector<Act> noActs;
    Monster m("Dragon", 300, 40, 20, 100, 3, BOSS, noActs);
    print_entity(m);

    assert(m.getName() == "Dragon");
    assert(m.getNbLoot() == 3);
    assert(m.getEntityType() == BOSS);
    assert(m.getCurrentMercy() == 0);
    assert(m.getMaxMercy() == 100);
    assert(!m.mercyValiddity());

    m.addMercy(60);
    assert(m.getCurrentMercy() == 60);
    assert(!m.mercyValiddity());

    m.addMercy(60);
    assert(m.getCurrentMercy() == 100);
    assert(m.mercyValiddity());

    cout << "Mercy : " << m.getCurrentMercy() << "/" << m.getMaxMercy() << "\n";
    cout << "Monster test passed\n" << endl;
    return;
}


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

#pragma endregion
void loader() {
    DataLoader loader("C:/Users/Paul Fecamp/CLionProjects/Alterdune/data");   // dossier adjacent ./data/

    // Charger les monstres (polymorphes)
    vector<Monster*> monsters = loader.loadMonsters();
    for (Monster* m : monsters) {
        print_entity(*m);
        // Nettoyage mémoire
        delete m;
    }

}


int main(){
    cout<<"hello world"<<endl ;
    return 0;
}