#include "combat.hpp"
#include <random>
using namespace std;


Combat::Combat(Player* player, Monster* monster, float multiplicator){
    this->player = player;
    this->monster = monster;
    this->multiplicator = multiplicator;
    this->nb_turn = 1;
}

float Combat::getMultiplicator(){
    return multiplicator;
}

void Combat::setMultiplicator(float x){
    multiplicator += x;
}

void Combat::fight(){
    int baseAtk = player->getAtk();
    int defense = monster->getDefense();

    int crit = rand()%11;
    int multiplicator = 1;
    if(crit <= 1){
        multiplicator = 1.2;
    }
    int damage = baseAtk + rand() % (monster->getmHp() - baseAtk + 1);
    damage -= monster->getDefense();
    monster->takeDamage(damage);
    cout << "The monster lost " << damage << "hp." << endl;
    cout << "The monster has " << monster->getcHp() << "/"<< monster->getmHp() << "HP" << endl;
}

void Combat::combat_phase(){
    bool combat = true;
    int choice;
    while(combat){
        cin >> choice;
        switch(choice){
            case 1:
                fight();
                if(monster->isDead()){
                    cout << "The monster is dead." << endl;
                    combat = false;
                }
                break;
            case 2: {
                vector<Item>& inventory = player->getInventory();
                if(inventory.empty()){
                    cout << "No item available." << endl;
                }
                player->printInventory();

                int index = -1;
                cout << "Which item do you want to use?" << endl;
                cin >> index;

                if(index < 0 || index >= inventory.size()){
                    cout << "Your choice isn't possible." << endl;
                    break;
                }

                Item item = inventory[index];
                if(!item.isUsable()){
                    cout << "This item doesn't have any use left." << endl;
                    break;
                }

                switch(item.getEffect()){
                    case HEAL:
                        player->heal(item.getStat());
                        cout << player->getName() << " healed " << item.getStat() << "hp." <<endl;
                        cout << "Current hp : " << player->getcHp() << "/" << player->getmHp() << endl;
                        break;

                    case DAMAGE:
                        monster->takeDamage(item.getStat());
                        cout << "The monster lost " << item.getStat() << "hp." << endl;
                        cout << "The monster has " << monster->getcHp() << "/"<< monster->getmHp() << "HP" << endl;
                        break;
                    
                    case BUFF:
                        player->setAtk(item.getStat());
                        cout << player->getName() << " a augmente ses degats de " << item.getStat() << "." << endl;
                        break;
                    
                    case DEBUFF:
                        monster->setDefense(item.getStat());
                        cout << monster->getName() << " a sa defense baisse de " << item.getStat() << "." << endl;
                        break;
                }
                item.addQuantity(-1);
                if(item.getQuantity() <= 0){
                    inventory.erase(inventory.begin() + index);
                }
                break;
            }
            
            case 3:
                
                break;
                
            case 4:
                if(monster->mercyValiddity() == true){
                    cout << monster->getName() << " est épargné par le majesteux, le génie, le prodigieux joueur. Votre grace ne sera pas oublié pas ce piètre monstre." << endl;
                    combat = false;
                }
                break;
        }
    }
    return;
}
