#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <limits>
#include <algorithm>
#include <random>

#include "entity.h"
#include "item.h"
#include "combat.h"
#include "frame.h"
#include "load.h"
#include "act.h"

using namespace std;

int max_encounter = 10;

static void pause() {
    cout << "\nEnter to continue";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}


static void showMainMenu(const Player& player, int encounters) {
    cout << "\n" << string(60, '-') << endl;
    cout << "Alterdune\t" << player.getName()
         << "  HP: " << player.getcHp() << "/" << player.getmHp()
         << "  |  Monsters : " << encounters << "/" << max_encounter << endl;
    cout << string(60, '-') << endl;
    cout << "  1 - Fight a monster\n";
    cout << "  2 - Statistiques\n";
    cout << "  3 - Inventory\n";
    cout << "  4 - Bestiary\n";
    cout << "  5 - Quit\n";
    cout << string(52, '-') << endl;
    cout << "Your choice : ";
}


static void showBestiary(const vector<Monster*>& monsters) {
    cout << "\n" << string(52, '=') << "\n";
    cout << "  Bestiary\n";
    cout << string(52, '=') << "\n";

    for (int i = 0; i < monsters.size(); i++) {
        const Monster* monsterTmp = monsters[i];
        string typeName;
        switch (monsterTmp->getEntityType()) {
            case NORMAL:
                typeName = "Normal";
                break;
            case MINIBOSS:
                typeName = "Miniboss";
                break;
            case BOSS:
                typeName = "Boss";
                break;
            default:
                typeName = "pb check csv";
        }
        cout << "\n  [" << i + 1 << "] " << monsterTmp->getName() << " (" << typeName << ")\n";
        cout << "  HP : " << monsterTmp->getmHp()
             << "  ATK : " << monsterTmp->getAtk()
             << "  DEF : " << monsterTmp->getDefense()
             << "  Mercy goal : " << monsterTmp->getMaxMercy()
             << "  Nb loot : " << monsterTmp->getNbLoot() << "\n";

        const auto& acts = monsterTmp->getActions();
        if (!acts.empty()) {
            cout << "  Action list : ";
            for (int j = 0; j < acts.size(); j++) {
                if (j > 0) cout << ", ";
                cout << acts[j].name << "(+" << acts[j].mercyValue << ")";
            }
            cout << "\n";
        }
    }
    cout << "\n" << string(52, '-') << "\n";
}


static void showEnding(int kills, int mercynb, bool gameover) {
    Frame::frameClear();
    cout << "\n\n" << string(60, '*') << "\n\n";

    if (gameover) {
        cout << "  GAME OVER\n\n";
        cout << "  You died\n";
    } else if (kills == 0 && mercynb > 0) {
        // ── FIN PACIFISTE ──────────────────────────────────────────
        cout << "  Pacifist ending\n\n";
        cout << "  You spared every monsters, congratulations !\n";
    } else if (mercynb == 0 && kills > 0) {
        // ── FIN GÉNOCIDAIRE ────────────────────────────────────────
        cout << "  Genocide Ending\n\n";
        cout << "  Nothing is alive, you incarnated death itself !\n";
    } else {
        // ── FIN NEUTRE ─────────────────────────────────────────────
        cout << "  Neutral ending\n\n";
        cout << "  You killed some, spared some.\n";
        cout << "  You played at your whim\n";

    }

    cout << "\nSummary\n";
    cout << "  Number of kills  : " << kills   << "\n";
    cout << "  Number of monster spared  : " << mercynb << "\n";
    cout << "\n" << string(60, '*') << "\n\n";
}


static void grantLoot(Player& player, Monster* monster, const vector<Item>& allItems) {
    int nb = monster->getNbLoot();
    if (nb <= 0 || allItems.empty()) return;

    cout << "\n  Vous recevez " << nb << " objet(s) :\n";
    for (int l = 0; l < nb; l++) {
        Item loot = allItems[rand() % allItems.size()];
        cout << "    - " << loot.getName() << "\n";
        player.addItem(loot);
    }
}


int main() {
    //pour le random (on utilise le temps pour la seed)
    srand(static_cast<unsigned>(time(nullptr)));
    
    load loader("../data"); 
    loader.loadActs();
    vector<Item> allItems = loader.loadItems();
    vector<Monster*> allMonsters = loader.loadMonsters();
    vector<Monster*> bestiaryList;

    if (allMonsters.empty()) {
        cerr << "?? pb chargement des monstres\n";
        return 1;
    }

    //création de la liste des monstres
    vector<Monster*> encounterPool;
    int regCount = 0;
    for (Monster* m : allMonsters) {
        if (m->getEntityType() != BOSS && regCount < 9) {
            encounterPool.push_back(m);
            regCount++;
        }
    }
    for (Monster* m : allMonsters) {
        if (m->getEntityType() == BOSS) {
            encounterPool.push_back(m);
            break;
        }
    }

    int max_encounter = encounterPool.size();

    Frame::frameMenu();
    //partie joueur
    string playerName;
    cout << "Enter your name : ";
    getline(cin, playerName);
    if (playerName.empty()) playerName = "Perlica";


    vector<Item> startInv;
    if (!allItems.empty()){
        startInv.push_back(allItems[1]); //sword
    }
    Player player(playerName, 100, 15, 5, startInv);

    int encounters = 0;
    int totalKills = 0;
    int totalMercy = 0;
    bool gameover = false;

    while (encounters < max_encounter && !gameover) {
        showMainMenu(player, encounters);

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1: {
                if (encounterPool.empty()) {
                    cout << "No monster\n";
                    pause();
                    break;
                }
                Monster* m = encounterPool.front();
                encounterPool.erase(encounterPool.begin());

                cout << "\nYou enter a fight with : " << m->getName() << "\n";
                cin.ignore(); // Prépare le buffer pour la pause de fin de combat
                
                Combat combat(&player, m);
                combat.combat_phase();
                encounters++;

                bool monsterDuplicate = false;
                for(Monster* monsterBestiary : bestiaryList){
                    if(monsterBestiary->getName() == m->getName()){
                        monsterDuplicate = true;
                        break;
                    }
                }
                if(!monsterDuplicate){
                    bestiaryList.push_back(m);
                }

                if (player.isDead()){
                    gameover = true;
                    break;
                }
                if (m->isDead()){
                    totalKills++;
                    grantLoot(player, m, allItems);
                }
                else if (m->mercyValiddity()){
                    totalMercy++;
                }
                
                pause();
                break;
            }

            case 2:
                print_entity(player);
                pause();
                break;

            case 3: {
                Frame::frameCombatInv(&player);

                auto& inv = player.getInventory(); 

                if (inv.empty()) {
                    pause();
                    break;
                }

                cout << "\n  Do you want to use an item ? (0 for no)\n";
                int itemIdx;
                cin >> itemIdx;
                cin.ignore();

                if (itemIdx > 0 && itemIdx <= (int)inv.size()) {
                    Item& selected = inv[itemIdx - 1];
                    
                    if (selected.getEffect() == HEAL) {
                        player.heal(selected.getStat());
                        cout << "  You used " << selected.getName() << ", you gained " << selected.getStat() << " HP\n";
                        selected.use();
                    } 
                    else if (selected.getEffect() == BUFF) {
                        player.setAtk(selected.getStat());
                        cout << "  You used " << selected.getName() << ". Your attack increased by " << selected.getStat() << endl;
                        selected.use();
                    }
                    else {
                        cout << "  This item isn't possible to use\n";
                    }
                    
                    //Si on a plusd'item
                    if (selected.getQuantity() <= 0) {
                        inv.erase(inv.begin() + (itemIdx - 1));
                    }
                }
                pause();
                break;
            }

            case 4:
                if(bestiaryList.empty()){
                    cout << "You're pokeMonster is empty :(" <<endl;
                }
                else{
                    showBestiary(bestiaryList);
                }
                pause();
                break;

            case 5:
                encounters = max_encounter;
                break;

            default:
                cin.ignore();
                pause();
                break;
        }
    }

    showEnding(totalKills, totalMercy, gameover);
    for (Monster* m : allMonsters) delete m;
    return 0;
}