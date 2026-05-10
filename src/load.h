#pragma once
#ifndef DATALOADER_H
#define DATALOADER_H
 
#include "entity.h"
#include "item.h"
#include <string>
#include <vector>
#include <stdexcept>

// ─── DataLoader ───────────────────────────────────────────────────────────────
// Fichiers attendus dans dataDir/ :
//
//   act.csv
//     nom;txt;mercy
//     Taunt;Le monstre vous défie !;15
//
//   items.csv
//     name;effect;stat;quantity
//     Potion;HEAL;30;3
//
//   monsters.csv
//     name;nbloot;entitytype;maxhp;atk;def;maxmercy;acts
//     Slime;1;NORMAL;80;10;5;60;Taunt/Joke
//     Toriel;2;BOSS;200;30;15;100;Comfort/Plead/Joke/Taunt
//
// ─────────────────────────────────────────────────────────────────────────────

class load {
public:
    explicit load(const std::string& dataDir = "../data");
 
    // Remplit la map globale Act_List — à appeler EN PREMIER
    void loadActs() const;
 
    std::vector<Item>     loadItems()    const;
    std::vector<Monster*> loadMonsters() const; // pointeurs → penser à delete
 
private:
    std::string dataDir_;
 
    std::string filePath(const std::string& filename) const; // ← prend bien le nom en param
 
    static std::vector<std::string> splitLine(const std::string& line, char sep = ';');
    static std::string              trim(const std::string& s);
    static Effect                   parseEffect(const std::string& s);
    static EntityType               parseEntityType(const std::string& s);
    static std::vector<Act>         parseActs(const std::string& field);
};
 
#endif