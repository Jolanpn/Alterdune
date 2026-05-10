#include "load.h"
#include "act.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <algorithm>
#include <iostream>

using namespace std;

// ─── Constructeur ─────────────────────────────────────────────────────────────
load::load(const string& dataDir) : dataDir_(dataDir) {}

// ─── filePath ─────────────────────────────────────────────────────────────────
string load::filePath(const string& filename) const {
    return dataDir_ + "/" + filename;
}

// ─── trim : supprime espaces/tabulations en début et fin ──────────────────────
string load::trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    size_t end   = s.find_last_not_of (" \t\r\n");
    return (start == string::npos) ? "" : s.substr(start, end - start + 1);
}

// ─── splitLine ────────────────────────────────────────────────────────────────
// Gère les champs entre guillemets ("act1|act2") pour éviter les faux séparateurs.
vector<string> load::splitLine(const string& line, char sep) {
    vector<string> fields;
    string current;
    bool inQuotes = false;

    for (char c : line) {
        if (c == '"') {
            inQuotes = !inQuotes;
        } else if (c == sep && !inQuotes) {
            fields.push_back(trim(current));
            current.clear();
        } else {
            current += c;
        }
    }
    fields.push_back(trim(current));
    return fields;
}

// ─── parseEffect ──────────────────────────────────────────────────────────────
Effect load::parseEffect(const string& s) {
    string up = s;
    transform(up.begin(), up.end(), up.begin(), ::toupper);
    if (up == "HEAL")   return HEAL;
    if (up == "DAMAGE") return DAMAGE;
    if (up == "BUFF")   return BUFF;
    if (up == "DEBUFF") return DEBUFF;
    throw invalid_argument("Effet inconnu : " + s);
}

// ─── parseEntityType ──────────────────────────────────────────────────────────
EntityType load::parseEntityType(const string& s) {
    string up = s;
    transform(up.begin(), up.end(), up.begin(), ::toupper);
    if (up == "NORMAL")   return NORMAL;
    if (up == "MINIBOSS") return MINIBOSS;
    if (up == "BOSS")     return BOSS;
    throw invalid_argument("Type de monstre inconnu : " + s);
}

// ─── parseActs ────────────────────────────────────────────────────────────────
// Le champ acts utilise '/' comme séparateur interne : "Taunt/Cry"
vector<Act> load::parseActs(const string& field) {
    vector<Act> acts;
    if (field.empty()) return acts;

    stringstream ss(field);
    string token;
    while (getline(ss, token, '/')) {
        string name = trim(token);
        if (!name.empty()) {
            Act a;
            a.name = name;
            acts.push_back(a);
        }
    }
    return acts;
}

// ─── loadItems ────────────────────────────────────────────────────────────────
// Format CSV attendu (avec en-tête) :
//   name,effect,stat,quantity
//   Potion,HEAL,30,3
vector<Item> load::loadItems() const {
    vector<Item> items;
    ifstream file(filePath("items.csv"));

    if (!file.is_open()) {
        cerr << "[load] Impossible d'ouvrir items.csv\n";
        return items;
    }

    string line;
    bool firstLine = true;

    while (getline(file, line)) {
        if (firstLine) { firstLine = false; continue; } // sauter l'en-tête
        if (trim(line).empty()) continue;               // ignorer les lignes vides

        vector<string> f = splitLine(line);
        if (f.size() < 4) {
            cerr << "[load] items.csv — ligne malformée ignorée : " << line << "\n";
            continue;
        }

        try {
            string name     = f[0];
            Effect effect   = parseEffect(f[1]);
            int    stat     = stoi(f[2]);
            int    quantity = stoi(f[3]);
            items.emplace_back(name, effect, stat, quantity);
        } catch (const exception& e) {
            cerr << "[load] items.csv — erreur : " << e.what() << " (ligne ignorée)\n";
        }
    }

    return items;
}

// ─── loadMonsters ─────────────────────────────────────────────────────────────
// Format CSV attendu (avec en-tête) :
//   name,type,mhp,atk,def,max_mercy,nb_loot,acts
//   Slime,NORMAL,80,10,5,3,1,"Taunt|Cry"
//
    vector<Monster*> load::loadMonsters() const {
    vector<Monster*> monsters;
    ifstream file(filePath("monsters.csv"));

    if (!file.is_open()) {
        cerr << "[load] Impossible d'ouvrir monsters.csv\n";
        return monsters;
    }

    string line;
    bool firstLine = true;

    while (getline(file, line)) {
        if (firstLine) { firstLine = false; continue; }
        if (trim(line).empty()) continue;

        vector<string> f = splitLine(line);
        if (f.size() < 8) {
            cerr << "[load] monsters.csv — ligne malformée ignorée : " << line << "\n";
            continue;
        }

        try {
            string     name      = f[0];
            EntityType type      = parseEntityType(f[1]);
            int        mhp       = stoi(f[2]);
            int        atk       = stoi(f[3]);
            int        def       = stoi(f[4]);
            int        maxMercy  = stoi(f[5]);
            int        nbLoot    = stoi(f[6]);
            vector<Act> acts     = parseActs(f[7]);

            Monster* m = nullptr;
            switch (type) {
                case NORMAL:   m = new Normal  (name, mhp, atk, def, maxMercy, nbLoot, acts); break;
                case MINIBOSS: m = new MiniBoss(name, mhp, atk, def, maxMercy, nbLoot, acts); break;
                case BOSS:     m = new Boss    (name, mhp, atk, def, maxMercy, nbLoot, acts); break;
            }
            if (m) monsters.push_back(m);

        } catch (const exception& e) {
            cerr << "[load] monsters.csv — erreur : " << e.what() << " (ligne ignorée)\n";
        }
    }

    return monsters;
}

vector<Act> load::loadActs() const {
    vector<Act> acts;
    ifstream file(filePath("act.csv"));

    if (!file.is_open()) {
        cerr << "[load] Impossible d'ouvrir act.csv\n";
        return acts;
    }

    string line;
    bool firstLine = true;

    while (getline(file, line)) {
        if (firstLine) { firstLine = false; continue; } // sauter l'en-tête (nom, txt, mercy)
        if (trim(line).empty()) continue;               // ignorer les lignes vides

        // splitLine doit être configuré pour utiliser la tabulation '\t' si nécessaire
        vector<string> f = splitLine(line);

        if (f.size() < 3) {
            cerr << "[load] act.csv — ligne malformée ignorée : " << line << "\n";
            continue;
        }

        try {
            string nom   = f[0];
            string txt   = f[1];
            int    mercy = stoi(f[2]);

            acts.emplace_back(nom, txt, mercy);
        } catch (const exception& e) {
            cerr << "[load] act.csv — erreur : " << e.what() << " (ligne ignorée)\n";
        }
    }

    return acts;
}

