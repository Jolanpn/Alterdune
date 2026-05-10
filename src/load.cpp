#include "load.h"
#include "act.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <algorithm>
#include <iostream>
#include <map>

using namespace std;

// ─── Définition du symbole extern déclaré dans act.h ─────────────────────────
map<string, Act> Act_List;

// ─── Constructeur ─────────────────────────────────────────────────────────────
load::load(const string& dataDir) : dataDir_(dataDir) {}

// ─── filePath : construit le chemin complet vers un fichier ──────────────────
//    CORRECTIF : l'ancienne version ignorait le paramètre et utilisait
//    une variable `filename` inexistante.
string load::filePath(const string& filename) const {
    return dataDir_ + "/" + filename;
}

// ─── trim ────────────────────────────────────────────────────────────────────
string load::trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    size_t end   = s.find_last_not_of(" \t\r\n");
    return (start == string::npos) ? "" : s.substr(start, end - start + 1);
}

// ─── splitLine ───────────────────────────────────────────────────────────────
// Séparateur par défaut : ';' (format CSV des fichiers du projet)
// Les champs entre guillemets ("act1/act2") ne sont pas coupés sur le séparateur.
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

// ─── parseEffect ─────────────────────────────────────────────────────────────
Effect load::parseEffect(const string& s) {
    string up = s;
    transform(up.begin(), up.end(), up.begin(), ::toupper);
    if (up == "HEAL")   return HEAL;
    if (up == "DAMAGE") return DAMAGE;
    if (up == "BUFF")   return BUFF;
    if (up == "DEBUFF") return DEBUFF;
    throw invalid_argument("Effet inconnu : " + s);
}

// ─── parseEntityType ─────────────────────────────────────────────────────────
EntityType load::parseEntityType(const string& s) {
    string up = s;
    transform(up.begin(), up.end(), up.begin(), ::toupper);
    if (up == "NORMAL")   return NORMAL;
    if (up == "MINIBOSS") return MINIBOSS;
    if (up == "BOSS")     return BOSS;
    throw invalid_argument("Type inconnu : " + s);
}

// ─── parseActs ───────────────────────────────────────────────────────────────
// Le champ acts utilise '/' comme séparateur : "Taunt/Joke/Cry"
// Chaque nom est recherché dans Act_List (loadActs() doit avoir été appelé avant).
vector<Act> load::parseActs(const string& field) {
    vector<Act> acts;
    if (field.empty()) return acts;

    stringstream ss(field);
    string token;
    while (getline(ss, token, '/')) {
        string name = trim(token);
        if (name.empty()) continue;

        auto it = Act_List.find(name);
        if (it != Act_List.end()) {
            acts.push_back(it->second);
        } else {
            // Act non trouvé dans la liste : on crée un act minimal
            Act a;
            a.name       = name;
            a.mercyValue = 10;
            a.message    = name + "...";
            acts.push_back(a);
            cerr << "[load] Act '" << name << "' non trouvé dans act.csv, valeur par défaut utilisée.\n";
        }
    }
    return acts;
}

// ─── loadActs ─────────────────────────────────────────────────────────────────
// Format : nom;txt;mercy
// Exemple : Taunt;Le monstre vous défie !;15
// Remplit la map globale Act_List.
void load::loadActs() const {
    ifstream file(filePath("act.csv"));
    if (!file.is_open()) {
        cerr << "[load] Impossible d'ouvrir act.csv\n";
        return;
    }

    string line;
    bool firstLine = true;

    while (getline(file, line)) {
        if (firstLine) { firstLine = false; continue; }
        if (trim(line).empty()) continue;

        vector<string> f = splitLine(line, ';');
        if (f.size() < 3) {
            cerr << "[load] act.csv — ligne malformée ignorée : " << line << "\n";
            continue;
        }

        try {
            Act a;
            a.name       = f[0];
            a.message    = f[1];
            a.mercyValue = stoi(f[2]);
            Act_List[a.name] = a;
        } catch (const exception& e) {
            cerr << "[load] act.csv — erreur : " << e.what() << " (ligne ignorée)\n";
        }
    }

}

// ─── loadItems ───────────────────────────────────────────────────────────────
// Format : name;effect;stat;quantity
// Exemple : Potion;HEAL;30;3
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
        if (firstLine) { firstLine = false; continue; }
        if (trim(line).empty()) continue;

        vector<string> f = splitLine(line, ';');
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
// Format : name;nbloot;entitytype;maxhp;atk;def;maxmercy;acts
//   f[0] = name
//   f[1] = nbloot
//   f[2] = entitytype   (NORMAL / MINIBOSS / BOSS)
//   f[3] = maxhp
//   f[4] = atk
//   f[5] = def
//   f[6] = maxmercy
//   f[7] = acts          (noms séparés par '/', ex : "Taunt/Joke")
//
// Renvoie des pointeurs alloués dynamiquement → à libérer par l'appelant.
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

        vector<string> f = splitLine(line, ';');
        if (f.size() < 8) {
            cerr << "[load] monsters.csv — ligne malformée ignorée : " << line << "\n";
            continue;
        }

        try {
            string      name     = f[0];
            int         nbLoot   = stoi(f[1]);
            EntityType  type     = parseEntityType(f[2]);
            int         mhp      = stoi(f[3]);
            int         atk      = stoi(f[4]);
            int         def      = stoi(f[5]);
            int         maxMercy = stoi(f[6]);
            vector<Act> acts     = parseActs(f[7]);

            Monster* m = nullptr;
            switch (type) {
                case NORMAL:   m = new Normal  (name, mhp, atk, def, maxMercy, nbLoot, acts); break;
                case MINIBOSS: m = new MiniBoss(name, mhp, atk, def, maxMercy, nbLoot, acts); break;
                case BOSS:     m = new Boss    (name, mhp, atk, def, maxMercy, nbLoot, acts); break;
                default: break;
            }
            if (m) monsters.push_back(m);

        } catch (const exception& e) {
            cerr << "[load] monsters.csv — erreur : " << e.what() << " (ligne ignorée)\n";
        }
    }

    return monsters;
}