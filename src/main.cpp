#include <iostream>
#include <string>
#include <vector>
#include <cassert> //note : pour les fonctions assert
#include "item.h"
#include "entity.h"
#include "load.h"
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
    Entity e ("knight", 100, 10, 5);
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
    load loader;

    // ─── Test loadItems ───────────────────────────────────────────────────────
    cout << "=== ITEMS ===\n";
    vector<Item> items = loader.loadItems();
    if (items.empty()) {
        cout << "Aucun item chargé.\n";
    } else {
        for (const Item& item : items) {
            cout << "  - " << item.getName()
                 << " | effet: " << item.getEffect()
                 << " | stat: "  << item.getStat()
                 << " | qté: "   << item.getQuantity()
                 << "\n";
        }
    }

    // ─── Test loadMonsters ────────────────────────────────────────────────────
    cout << "\n=== MONSTERS ===\n";
    vector<Monster*> monsters = loader.loadMonsters();
    if (monsters.empty()) {
        cout << "Aucun monstre chargé.\n";
    } else {
        for (Monster* m : monsters) {
            cout << "  - " << m->getName()
                 << " | type: " << m->getEntityType()
                 << " | HP: "   << m->getmHp()
                 << " | ATK: "  << m->getAtk()
                 << " | DEF: "  << m->getDefense()
                 << " | mercy: "<< m->getMaxMercy()
                 << " | loot: " << m->getNbLoot()
                 << " | acts: [";
            cout << "]\n";
            delete m; // libération mémoire
        }
    }

    cout << "\n=== ACTS ===\n";
    vector<Act> acts = loader.loadActs();
    if (acts.empty()) {
        cout << "Aucun act chargé.\n";
    } else {
        for (const Act& a : acts) {
            cout << "  - " << a.name
                 << " | txt: \""  << a.txt << "\""
                 << " | mercy: "  << a.mercy
                 << "\n";
        }
    }

}


int main(){
    cout<<"hello world"<<endl ;
    return 0;
}