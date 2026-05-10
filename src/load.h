#pragma once
#ifndef DATALOADER_HPP
#define DATALOADER_HPP

#include "entity.hpp"
#include "item.hpp"
#include <string>
#include <vector>
#include <stdexcept>

// ─── DataLoader ───────────────────────────────────────────────────────────────
// Charge les fichiers CSV situés dans un dossier adjacent (ex: ./data/).
//
// Structure attendue des fichiers :
//
//   items.csv
//     name,effect,stat,quantity
//     Potion,HEAL,30,3
//
//   monsters.csv
//     name,type,mhp,atk,def,max_mercy,nb_loot,acts
//     Slime,NORMAL,80,10,5,3,1,"Taunt|Cry"
//     Toriel,BOSS,200,30,15,5,2,"Comfort|Plead|Joke"
//
// ─────────────────────────────────────────────────────────────────────────────

class load {
public:

    explicit load(const std::string& dataDir = "C:/Users/Paul Fecamp/CLionProjects/Alterdune/data");

    std::vector<Item>    loadItems()    const;

    // Charge tous les monstres depuis monsters.csv
    // Renvoie des pointeurs (polymorphisme : Normal / MiniBoss / Boss)
    std::vector<Monster*> loadMonsters() const;

private:
    std::string dataDir_;

    // Utilitaires
    static std::vector<std::string> splitLine(const std::string& line, char sep = ',');
    static std::string              trim(const std::string& s);
    static Effect                   parseEffect(const std::string& s);
    static EntityType               parseEntityType(const std::string& s);
    static std::vector<Act>         parseActs(const std::string& field);

    std::string filePath(const std::string& filename) const;
};

#endif // DATALOADER_HPP
