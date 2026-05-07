#pragma once
#ifndef FRAME_HPP
#define FRAME_HPP

#include "entity.hpp"
#include <string>

// Forward-declaration pour éviter l'inclusion circulaire avec combat.hpp
class Combat;

namespace Frame {

    // Frame pour l'affichage des stats
    void frameCombatFrame(const Player* player, const Monster* monster);

    // choix des 4 actions
    void frameCombatChoice();

    //boite pour le msg
    void frameCombatMessage(const std::string& message);

    // choix des actions
    void frameCombatActs(const Monster* monster);

    // inventaire
    void frameCombatInv(const Player* player);

    // affichage victoire
    void frameCombatVictory(const Monster* monster);

    // pour la mercy, fusionner avec victoire peut-être? on verra
    void frameCombatMercy(const Monster* monster);

    // Menu
    void frameMenu();

    // reset menu
    void frameClear();
}

#endif