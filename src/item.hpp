#include <iostream>
#include <list>
#include <string>

enum effects {HEAL, DAMAGE, BUFF, DEBUFF};

class Item{
    public:
        string name;
        effects effect;
        int stat;
        
        Item(string name, effects effect, int stat){
            this->name = name;
            this->effect = effect;
            this->stat = stat;
        }
};