#include <iostream>
#include <string>
#include <list>
using namespace std;

/*
file :
main.cpp
Menu du jeu


game.cpp
game.h
Gestion des tours entre joueur et monstres
mechanique de jeu

map.cpp
h.cpp
Génération et affichage de la map
Gestion des déplacements du joueur 

fait pour l'instant
entity.cpp
entity.h
gestion des monstres et du joueur. (l’héritage)


ending.cpp
ending.h
Fichier pour la gestion des fins de partie. Potentiellement je peux l'enlever.
*/

class Menu{
    public:
        void main_menu(){
            cout << "\t\t\t=====AlterDune=====" <<endl;
            cout << "1 - New Game" << endl;
            cout << "2 - Bestiary" << endl;
            cout << "3 - Exit" << endl;
        };
        
        //Récupéré les stats des monstres depuis le csv
        void bestiary(){
            cout << "\t\t\t=====Bestiary=====" <<endl;
        }

        string getInput(){
            string input;
            int check;
            do{
                cin >> input;
                check = stoi(input);
            }while(check < 1 || check > 3);
            return input;
        };
};
