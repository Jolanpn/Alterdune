

#ifndef ALTERDUNE_LOAD_H
#define ALTERDUNE_LOAD_H
#pragma once

#include <vector>
#include "entity.hpp"

Database Loader::loadAll()
{

    std::ifstream monsterFile("C:/Users/Paul Fecamp/CLionProjects/Alterdune/data/monsters.csv");

    if (monsterFile.is_open())
    {
        std::string line;

        getline(monsterFile, line);

        while (getline(monsterFile, line))
        {
            std::stringstream ss(line);

            Monster m;

            std::string temp;

            getline(ss, m.name, ',');

            getline(ss, temp, ',');
            m.level = std::stoi(temp);

            getline(ss, m.type, ',');

            getline(ss, temp, ',');
            m.hp = std::stoi(temp);

            getline(ss, temp, ',');
            m.attack = std::stoi(temp);

            getline(ss, temp, ',');
            m.defense = std::stoi(temp);

            getline(ss, temp, ',');
            m.xp = std::stoi(temp);

            db.monsters.push_back(m);
        }

        monsterFile.close();
    }

    /*
    =========================
              ITEMS
    =========================
    */

    std::ifstream itemFile("C:/Users/Paul Fecamp/CLionProjects/Alterdune/data/items.csv");

    if (itemFile.is_open())
    {
        std::string line;

        getline(itemFile, line);

        while (getline(itemFile, line))
        {
            std::stringstream ss(line);

            Item i;

            std::string temp;

            getline(ss, i.name, ',');

            getline(ss, i.type, ',');

            getline(ss, temp, ',');
            i.value = std::stoi(temp);

            getline(ss, temp, ',');
            i.rarity = std::stoi(temp);

            db.items.push_back(i);
        }

        itemFile.close();
    }


#endif //ALTERDUNE_LOAD_H
