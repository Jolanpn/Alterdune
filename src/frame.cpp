#include "frame.h"
#include <iostream>
#include <string>
#include <vector>

using namespace std;

//https://learn.microsoft.com/fr-fr/cpp/cpp/namespaces-cpp?view=msvc-170
namespace Frame {
int width = 50; //
int width_int = width - 2;
int hpBar = 10;

static string entityToString(EntityType type){
    switch (type){
        case 1:
            return "Normal";
            break;
        case 2:
            return "MiniBoss";
            break;
        case 3:
            return "Boss";
            break;
    }
    return "None";
}

static string calcBar(int cHp, int mHp, int length = hpBar) {
    if (mHp <= 0){
        string result = "["+ string(length, ' ') +"]";
        return result;
    }
    int percentageChar = cHp * length/mHp;

    return "[" + string(percentageChar, '*') + string(length - percentageChar, ' ') + "]";
}


//center l'affichage texte
static string centerMsg(const string& msg, int width) {
    int padding = width - msg.size(); //flashback du css
    if (padding <= 0){
        return msg;
    }
    int left  = padding / 2;
    int right = padding - left;
    return string(left, ' ') + msg + string(right, ' ');
}

//remplir normalement
static string rightMsg(const string& msg, int width) {
    int padding = width - msg.size();
    if(padding > 0){
        return "  " + msg + string(padding, ' ');
    }
    else{
        return "  " + msg;
    }
}

//vérifier si ces ascii marchent pour faire une boite clean (ᵕ—ᴗ—)
//https://outils-javascript.aliasdmc.fr/encodage-caracteres-speciaux/encode-caractere-2015-html-css-js-autre.html
static void topFrame() {
    cout << string(width, '_') << endl;
}

static void middleSeparationFrame() {
    cout << "|" << string(width_int, '-') << "|\n";
}

static void botFrame() {
    cout << string(width, '-') << endl;
}

static void middleVoidFrame() {
    cout << "|" << string(width_int, ' ') << "|\n";
}

// Ligne de boîte avec contenu (padding automatique à droite)
static void rightMessage(const string& message) {
    cout << "|" << rightMsg(message, width_int - 2) << "|\n";
}

// Ligne centrée
static void centerMessage(const string& content) {
    cout << "|" << centerMsg(content, width_int) << "|\n";
}


//pour l'uid
//https://www.gameuidatabase.com/gameData.php?id=1378
void frameCombatFrame(const Player* player, const Monster* monster) {
    cout << "\n";
    //pt monster
    topFrame();
    string monsterName = monster->getName();
    string monsterEntity = " <" + entityToString(monster->getEntityType()) + ">";
    string statMonster = "ATK " + to_string(monster->getAtk()) + "  " + "DEF " + to_string(monster->getDefense());
    int spaceNameStat = width_int - 2 - monsterName.size() - monsterEntity.size() - statMonster.size();
    rightMessage(monsterName + monsterEntity + string(spaceNameStat, ' ') + statMonster);


    string hpBar = calcBar(monster->getcHp(), monster->getmHp());
    string statHp = to_string(monster->getcHp()) + " / " + to_string(monster->getmHp());
    rightMessage("HP " + hpBar + "  " + statHp);

    string mercyBar = calcBar(monster->getCurrentMercy(), monster->getMaxMercy());
    string statMercy = to_string(monster->getCurrentMercy()) + " / " + to_string(monster->getMaxMercy());
    rightMessage("Mercy " + mercyBar + "  " + statMercy);

    middleSeparationFrame();
    
    //pt player
    string namePlayer = "Player : " + player->getName();
    string statPlayer = "ATK " + to_string(player->getAtk()) + "  " + "DEF " + to_string(player->getDefense());
    int spacePlayer = width_int - 2 - namePlayer.size() - statPlayer.size();
    rightMessage(namePlayer + string(spacePlayer, ' ')  + statPlayer);

    string hpBarPlayer   = calcBar(player->getcHp(), player->getmHp());
    string hpPlayer = to_string(player->getcHp()) + " / " + to_string(player->getmHp());
    rightMessage("HP " + hpBarPlayer + "  " + hpPlayer);
    botFrame();
}


void frameCombatChoice() {
    cout << "\n";
    topFrame();
    centerMessage("  [ FIGHT ]    [ ITEM ]    [ ACT ]    [ MERCY ]  ");
    centerMessage("      1           2           3           4      ");
    botFrame();
    cout << "  Your choice : ";
}


void frameCombatMessage(const string& msg) {
    topFrame();
    middleVoidFrame();
    rightMessage(msg);
    middleVoidFrame();
    botFrame();
}

//https://www.gameuidatabase.com/uploads/Undertale03082022-110156-34719_thumb.jpg
void frameCombatActs(const Monster* monster) {
    const vector<Act>& actions = monster->getActions();
    cout << "\n";
    topFrame();
    rightMessage(monster->getName() + "can take which action? : ");
    middleVoidFrame();

    if (actions.empty()) {
        rightMessage("Aucune action possible");
    }
    else {
        for (int i = 0; i < actions.size(); i++) {
            string action = "  * " + to_string(i + 1) + " " + actions[i].name;
            rightMessage(action);
        }
    }
    botFrame();
    cout << "  Your choice : ";
}


//idée
//https://www.gameuidatabase.com/uploads/Undertale03082022-110156-16072.jpg
//a changer car ils stackent pas les items sur l'image
void frameCombatInv(Player* player) {
    const vector<Item>& inv = player->getInventory();
    cout << "\n";
    topFrame();
    rightMessage(" Inventory of : " + player->getName());
    middleSeparationFrame();
    middleVoidFrame();


    if (inv.empty()) {
        rightMessage("  empty.");
    }
    else {
        int widthInv = 30;
        for (int i = 0; i < inv.size(); i++){
            string item = "  " + to_string(i+1) + " - " + inv[i].getName() + " : "
                            + to_string(inv[i].getQuantity())
                            + " - [" + effect_to_string(inv[i].getEffect())
                            + " +" + to_string(inv[i].getStat()) + "]";
            rightMessage(item);
        }
    }
    botFrame();
}


//https://www.gameuidatabase.com/uploads/Undertale03082022-110158-60010_thumb.jpg
void frameCombatVictory(const Monster* monster) {
    cout << "\n";
    topFrame();
    middleVoidFrame();
    rightMessage(" * You slained " + monster->getName() + " !");
    rightMessage(" * You earned : " + to_string(monster->getNbLoot()) + " items.");
    middleVoidFrame();
    botFrame();
    cout << "\n";
}


void frameCombatMercy(const Monster* monster) {
    cout << "\n";
    topFrame();
    middleVoidFrame();
    rightMessage(" * You spared " + monster->getName() + " !");
    rightMessage(" * " + monster->getName() + " flee.");
    middleVoidFrame();
    botFrame();
    cout << "\n";
}

// ── drawTitleScreen ───────────────────────────────────────────────────────────
void frameMenu() {
    cout << string(61, '_') << endl;
    cout << '|' << string(59, ' ') << '|' << endl;
    cout << "|  " << R"(    _    _   _____ _____ ____  ____  _   _ _   _ _____   |
|     / \  | | |_   _| ____|  _ \|  _ \| | | | \ | | ____|  |
|    / _ \ | |   | | |  _| | |_) | | | | | | |  \| |  _|    |
|   / ___ \| |___| | | |___|  _ <| |_| | |_| | |\  | |___   |
|  /_/   \_\_____|_| |_____|_| \_\____/ \___/|_| \_|_____|)"  << "  |" << endl;
    cout << '|' << string(59, ' ') << '|' << endl;
    cout << string(61, '-') << endl;
    cout << "\n";
}

// ── clearScreen ───────────────────────────────────────────────────────────────
void frameClear() {
    cout << "\033[2J\033[H";
}

}