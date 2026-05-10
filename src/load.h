#pragma once
#ifndef DATALOADER_H
#define DATALOADER_H

#include "entity.h"
#include "item.h"
#include <string>
#include <vector>
#include <stdexcept>

class load {
public:
    explicit load(const std::string& dataDir = "C:/Users/Paul Fecamp/CLionProjects/Alterdune/data");

    std::vector<Item>     loadItems()    const;
    std::vector<Monster*> loadMonsters() const;
    std::vector<Act>      loadActs()     const;

private:
    std::string dataDir_;

    static std::vector<std::string> splitLine(const std::string& line, char sep = ',');
    static std::string              trim(const std::string& s);
    static Effect                   parseEffect(const std::string& s);
    static EntityType               parseEntityType(const std::string& s);
    static std::vector<Act>         parseActs(const std::string& field); // ← ajouté

    std::string filePath(const std::string& filename) const; // ← paramètre nommé
};

#endif // DATALOADER_H