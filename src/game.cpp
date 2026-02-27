#include "entity.hpp"
#include <random>
#include <iostream>
#include <bits/stdc++.h>
using namespace std;

class combat{
    public:
        void combat_phase(Player& player, Monster& ennemy){
            bool end = false;
            while(!end){
                cout << "Choose the action you want to do : " << endl;
                cout << "1. ATTACK" << endl;
                cout << "2. ACT" << endl;
                cout << "3. ITEM" << endl;
                cout << "4. MERCY" << endl;
                int choice;
                cin >> choice;
                int action_value;
                switch(choice){
                    case 1:{
                        action_value = rand() % (player.getmHp() + 1);
                        ennemy.takeDamage(action_value);
                        if(ennemy.getmHp() <= 0){
                            end = true;
                            cout << "You won the fight.\n Killcount: " << player.getKillcount() + 1 << endl;
                            player.increaseKillcount();
                            return;
                        }
                        break;
                    }
                    case 2:{
                        break;
                    }

                    case 3:{
                        break;
                    }

                    case 4:{
                        action_value = rand() % (101);
                        ennemy.takeMercy(action_value);
                        if(ennemy.getMercy() >= maxMercy){
                            end = true;
                            cout << "You spared the monster" << endl;
                        }
                    }
                }

                //Ennemy turn
                if(!end){
                    action_value = rand() % (player.getmHp() + 1);
                    player.takeDamage(action_value);
                    if(player.getmHp() <= 0){
                        end = true;
                        cout << "Game Over" << endl;
                        return;
                    }
                }
            }
        }
    private:
        int maxMercy = 100;
        list<string> actions = {"ATTACK", "ACT", "ITEM", "MERCY"};
        map<string, int> effects = {};
};
