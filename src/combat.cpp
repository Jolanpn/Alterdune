#include "combat.h"
#include "frame.h"
#include <random>
using namespace std;


Combat::Combat(Player* player, Monster* monster, float multiplicator){
    this->player = player;
    this->monster = monster;
    this->multiplicator = multiplicator;
    this->nb_turn = 1;
}
int Combat::getNb_turn() const{
    return nb_turn;
}
Player* Combat::getPlayer(){
    return player;
}
Monster* Combat::getMonster(){
    return monster;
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

    float critChance = (rand()%101)/10.0f;
    float fightMultiplicator = this->multiplicator;
    if(critChance <= 1.0f){
        fightMultiplicator = 1.2f;
    }
    int damage = baseAtk + rand() % (monster->getmHp() - baseAtk + 1);
    damage *= fightMultiplicator;
    damage -= monster->getDefense();
    if(damage < 0){
        damage = 0;
    }
    monster->takeDamage(damage);
    Frame::frameCombatMessage("The monster lost : " + to_string(damage) + " hp.");
}

void Combat::monsterTurn(){
    int baseAtk = monster->getAtk();
    int defense = player->getDefense();
    int damage = rand() % ((player->getmHp()/6) - baseAtk + 1);
    damage -= defense;
    if(damage < 0){
        damage = 0; //car LE MONSTRE A SOIGNE LE JOUEUR LORS DES TESTS
    }
    player->takeDamage(damage);
    Frame::frameCombatMessage("The player lost : " + to_string(damage) + " hp.");
}

void Combat::combat_phase(){
    bool combat = true;
    int choice;

    while(combat){
        Frame::frameCombatFrame(player, monster);
        Frame::frameCombatChoice();
        cin >> choice;
        bool choiceDone = false;
        switch(choice){
            case 1:
                fight();
                choiceDone = true;
                if(monster->isDead()){
                    Frame::frameCombatVictory(monster);
                    player->increaseKillcount();
                    combat = false;
                    choiceDone = false;
                }
                break;
            case 2: {
                vector<Item>& inventory = player->getInventory();
                if(inventory.empty()){
                    Frame::frameCombatMessage("Your Inventory is empty");
                }
                
                //inventory
                Frame::frameCombatInv(player);

                int index = -1;
                cout << "Which item do you want to use?" << endl;
                cin >> index;
                if(index == 0){
                    break;
                }

                if(index < 0 || index >= (inventory.size()+1)){
                    Frame::frameCombatMessage("Your choice isn't possible.");
                    break;
                }
                index--; //car l'affichage commence à 1 pour l'inventaire
                Item& item = inventory[index];
                if(!item.isUsable()){
                    Frame::frameCombatMessage("This item doesn't have any use left.");
                    break;
                }

                switch(item.getEffect()){
                    case HEAL:
                        player->heal(item.getStat());
                        Frame::frameCombatMessage(player->getName() + " healed " + "hp.");
                        break;

                    case DAMAGE:
                        monster->takeDamage(item.getStat());
                        Frame::frameCombatMessage("The monster lost " + to_string(item.getStat()) + "hp.");
                        break;
                    
                    case BUFF:
                        player->setAtk(item.getStat());
                        Frame::frameCombatMessage(player->getName() + " buffed his atk by " + to_string(item.getStat()) + ".");
                        break;
                    
                    case DEBUFF:
                        monster->setDefense(item.getStat());
                        Frame::frameCombatMessage(monster->getName() + " a sa defense baisse de " + to_string(item.getStat()) + ".");
                        break;
                }
                item.use();
                choiceDone = true;
                if(!item.isUsable()){
                    inventory.erase(inventory.begin() + index);
                }
                
                //if monster died from damage
                if(monster->isDead()){
                    Frame::frameCombatVictory(monster);
                    player->increaseKillcount();
                    combat = false;
                    choiceDone = false;
                }
                break;
            }
            
            case 3: {
                const vector<Act>& actions = monster->getActions();
                if(actions.empty()){
                    Frame::frameCombatMessage("Ce monstre ne possède aucune action spéciale.");
                    break;
                }

                Frame::frameCombatActs(monster);
                int actionChoice;
                cin >> actionChoice;

                // On ajuste l'index car l'affichage commence à 1
                if(actionChoice < 1 || actionChoice > actions.size()){
                    Frame::frameCombatMessage("Your choice isn't possible.");
                    break;
                }
                
                const Act& action = actions[actionChoice - 1];
                monster->addMercy(action.mercyValue);
                Frame::frameCombatMessage("You used : " + action.name + ".");
                Frame::frameCombatMessage("The mercy of " + monster->getName() + " increased by " + to_string(action.mercyValue) + ".");
                choiceDone = true;
                break;
            }
                
            case 4:
                if(monster->mercyValiddity() == true){
                    Frame::frameCombatMercy(monster);
                    combat = false;
                }
                else{
                    Frame::frameCombatMessage(monster->getName() + "has a lot of will," + "mercy failed...");
                    choiceDone = true;
                }
                break;

            default :
                Frame::frameCombatMessage("Invalid choice.");
                break;
        }

        if(combat && !monster->isDead() && choiceDone){
            monsterTurn();
            if(player->isDead()){
                Frame::frameCombatMessage("You lost");
                combat = false;
            }
        }

        nb_turn++;
    }
    return;
}
