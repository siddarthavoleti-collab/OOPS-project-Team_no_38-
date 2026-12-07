#include "environment.h"
#include "errors.h"

#include <cstdlib> // Provides rand() (random integer generator) and srand() (sets random seed).
#include <iostream>
#include <utility> // Provides std::move to transfer strings without copying.

using namespace std;

const Species* roll(int chance, const Species list[], int count) {
    if (rand() % 100 >= chance) return nullptr;
    return &list[rand() % count];
}

// Function template: works with any pointer type T* to safely store it in a vector.
template <typename T>
T* keep(vector<T*>& objects, T* object) {
    try {
        objects.push_back(object); // Appends the pointer to the vector.
    } catch (...) {
        delete object; // Prevents memory leak if push_back fails.
        throw;
    }
    return object;
}

// Helper function to prompt the user for a potion tier and apply it.
bool chooseAndUsePotion(trainer& player) {
    cout << "Choose potion: (1) Normal 20%  (2) Super 50%  (3) Hyper 100%\n> ";
    string pick;
    if (!getline(cin, pick)) return false;

    int tier = 0;
    if (pick == "1") tier = 1;
    else if (pick == "2") tier = 2;
    else if (pick == "3") tier = 3;
    else {
        cout << "Invalid potion choice.\n";
        return false;
    }

    if (!player.usePotion(tier)) {
        cout << "You don't have a " << trainer::getPotionName(tier)
             << " or your partner is already at full/zero HP.\n";
        return false;
    }
    cout << trainer::getPotionName(tier) << " used! "
         << player.partner()->getName() << " now has "
         << player.partner()->getHp() << '/' << player.partner()->getMaxHp() << " HP.\n";
    return true;
}

Environment::Environment(unsigned seed) {
    srand(seed); // Initializes the random number generator with the given seed.
    makeMap(minSize);
}

void Environment::makeMap(int size) {
    mapSize = size;
    row = column = size / 2;
    for (int r = 0; r < size; ++r) {
        for (int c = 0; c < size; ++c) {
            map[r][c] = rand() % 2 == 0 ? 'F' : 'L';
        }
    }
    // Keep both habitats accessible directly from camp.
    const bool forestLeft = rand() % 2 == 0;
    map[row][column - 1] = forestLeft ? 'F' : 'L';
    map[row][column + 1] = forestLeft ? 'L' : 'F';
    map[row][column] = 'C';
}

ostream& operator<<(ostream& out, const Environment& game) {
    out << "\nMap\n";
    for (int r = 0; r < game.mapSize; ++r) {
        for (int c = 0; c < game.mapSize; ++c) {
            const char tile = game.map[r][c];
            if (r == game.row && c == game.column) out << '[' << tile << ']';
            else out << ' ' << tile << ' ';
        }
        out << '\n';
    }
    return out << "[ ] Your position | F Forest | L Lake | C Camp\n";
}

istream& operator>>(istream& in, Environment& game) {
    int size;
    if (in >> size) {
        if (size < Environment::minSize || size > Environment::maxSize) {
            in.setstate(ios::failbit); // Marks the input stream as failed if size is out of bounds.
        } else {
            game.makeMap(size);
        }
    }
    return in;
}

Environment::~Environment() {
    for (auto* t : trainers) delete t;
    for (auto* p : pokemons) delete p;
}

trainer* Environment::addTrainer(string name, int coins, int level) {
    auto* result = keep(trainers, new trainer(move(name), nextTrainerId, coins, level));
    ++nextTrainerId;
    return result;
}

pokemon* Environment::addPokemon(string name, string type, int level,
                                 int hp, int attack) {
    return keep(pokemons, new pokemon(move(name), move(type),
                                      level, -1, hp, attack));
}

bool Environment::battle(trainer& player, pokemon& wild, bool canCatch) {
    const auto& partner = *player.partner();
    if (canCatch) {
        cout << "A wild " << wild.getName() << " appeared!\n"
             << "To catch it, bring its HP to half or lower while it is still standing.\n";
    } else {
        cout << "The camp champion sends out " << wild.getName() << "!\n";
    }

    string action;
    while (partner.getHp() > 0) {
        cout << "\nYou: " << partner << "\nWild: " << wild
             << "\n(1) Attack  ";
        if (canCatch) cout << "(2) Throw Capture Ball  ";
        cout << "(3) Potion  (4) Leave\n> ";
        if (!getline(cin, action) || action == "4") return false;

        if (action == "1") {
            for (int i = 1; i <= pokemon::moveCount; ++i) {
                cout << i << ") " << partner.getMove(i) << '\n';
            }
            cout << "Choose a move, or Enter to go back.\n> ";
            if (!getline(cin, action)) return false;
            if (action.size() != 1 || action[0] < '1' || action[0] >= '1' + pokemon::moveCount) {
                if (!action.empty()) cout << "Choose a listed move.\n";
                continue;
            }
            player.strike(wild, action[0] - '0');
        } else if (action == "2" && canCatch) {
            if (wild.getHp() > wild.getMaxHp() / 2) {
                cout << "It is still too strong to catch.\n";
                continue;
            }
            if (!player.useBall()) {
                cout << "Your bag is out of Capture Balls. Buy more at camp.\n";
                continue;
            }
            auto* caught = addPokemon(wild.getName(), wild.getType(), wild.getLevel(),
                                      wild.getMaxHp(), wild.getAttack());
            caught->takeDamage(wild.getMaxHp() - wild.getHp());
            player.catchPokemon(*caught);
            player.addCoins(5);
            player.gainXp(25);
            cout << caught->getName() << " joined your team. You earned 5 coins and 25 XP.\n";
            return false;
        } else if (action == "3") {
            if (!chooseAndUsePotion(player)) {
                continue;
            }
        } else {
            cout << "Choose an action from the battle menu.\n";
            continue;
        }

        if (wild.getHp() == 0) {
            cout << wild.getName() << " died fighting for its life... RIP. Just kidding, it fainted!\n";
            player.addCoins(10);
            player.gainXp(25);
            cout << "You won the battle and earned 10 coins and 25 XP.\n";
            return true;
        }
        player.takeStrike(wild);
        if (partner.getHp() == 0) {
            cout << partner.getName() << " died fighting for its life... RIP. Just kidding, it fainted!\n";
        }
    }
    return false;
}

void Environment::play() {
    auto& player = *addTrainer("Explorer", 20);
    player.catchPokemon(*addPokemon("Pikachu", "electric", 1, 60, 14));

    const Forest forest;
    const Lake lake;
    const int camp = mapSize / 2;
    row = column = camp;

    cout << "Wildlife Trail\n"
         << "Earn 25 XP by catching or defeating wild Pokemon. Reach level 2 to unlock the lake.\n"
         << "Win a lake battle to earn the Trail Badge, then challenge the camp champion.\n"
         << "Camp heals your team and sells supplies.\n";

    string command;
    while (true) {
        cout << *this;
        player.showPartner(cout);
        player.showProgress();
        player.showItems();
        cout << "Move with w/a/s/d | t Team | p Potion | q Quit\n";
        if (map[row][column] == 'C') {
            cout << "g Challenge camp champion (requires the Trail Badge)\n";
            cout << "Camp shop: (1) Normal Potion " << trainer::getPotionPrice(1)
                 << "c | (2) Super Potion " << trainer::getPotionPrice(2)
                 << "c | (3) Hyper Potion " << trainer::getPotionPrice(3)
                 << "c | (c) Capture Ball " << trainer::captureBallPrice << "c\n";
            cout << "Camp actions: (r) Release Pokemon | (x) Trade with Camper\n";
        }
        cout << "> ";
        if (!getline(cin, command) || command == "q") break;

        int nextRow = row;
        int nextColumn = column;
        if (command == "w") --nextRow;
        else if (command == "s") ++nextRow;
        else if (command == "a") --nextColumn;
        else if (command == "d") ++nextColumn;
        else if (command == "t") {
            cout << player;
            cout << "Choose a partner by number (1-9), or press Enter to go back.\n> ";
            if (!getline(cin, command)) break;
            if (command.empty()) continue;

            // static_cast<size_t> converts the numeric digit ('1'-'9') to an unsigned vector index.
            if (command.size() != 1 || command[0] < '1' || command[0] > '9' ||
                !player.selectPartner(static_cast<size_t>(command[0] - '0'))) {
                cout << "Choose a listed Pokemon with HP remaining.\n";
            }
            continue;
        } else if (command == "p") {
            chooseAndUsePotion(player);
            continue;
        } else if ((command == "1" || command == "2" || command == "3") && map[row][column] == 'C') {
            int tier = command[0] - '0';
            cout << (player.buyPotion(tier)
                     ? string(trainer::getPotionName(tier)) + " added to your bag.\n"
                     : "Not enough coins.\n");
            continue;
        } else if (command == "r" && map[row][column] == 'C') {
            cout << player << "Enter exact name of Pokemon to release: ";
            string targetName;
            if (!getline(cin, targetName) || targetName.empty()) continue;
            if (player.partner() && player.partner()->getName() == targetName) {
                cout << "Switch your active partner first before releasing.\n";
            } else if (player.releasePokemon(targetName)) {
                cout << targetName << " was released back into the wild.\n";
            } else {
                cout << "Could not find " << targetName << " on your team.\n";
            }
            continue;
        } else if (command == "x" && map[row][column] == 'C') {
            trainer camper("Camper Leo", 99, 10, 1);
            auto* eevee = addPokemon("Eevee", "normal", 2, 55, 13);
            camper.catchPokemon(*eevee);
            cout << "Camper Leo offers " << *eevee << "\nEnter your Pokemon's name to trade: ";
            string myMon;
            if (!getline(cin, myMon) || myMon.empty()) continue;
            if (player.trade(camper, myMon, "Eevee")) {
                cout << "Trade successful! Eevee joined your team.\n";
            } else {
                cout << "Trade failed. Check the name and try again.\n";
            }
            continue;
        } else if (command == "g" && map[row][column] == 'C') {
            if (!player.hasBadge("Trail Badge")) {
                cout << "Earn the Trail Badge at the lake to challenge the champion.\n";
            } else if (player.hasBadge("Champion Badge")) {
                cout << "You already hold the Champion Badge.\n";
            } else {
                pokemon rival("Raichu", "electric", 3, -1, 70, 15);
                if (battle(player, rival, false)) {
                    player.winGym("Champion Badge");
                    player.addCoins(30);
                    cout << "Champion Badge earned! You received 30 bonus coins.\n";
                }
                if (player.partner()->getHp() == 0) {
                    player.healTeam();
                    cout << "Your partner fainted. Camp restored your team.\n";
                }
            }
            continue;
        } else if (command == "c" && map[row][column] == 'C') {
            cout << (player.buyCaptureBall() ? "Capture Ball added to your bag.\n" :
                          "You don't have enough coins for a Capture Ball.\n");
            continue;
        } else {
            cout << "Choose a command from the menu.\n";
            continue;
        }

        if (nextRow < 0 || nextRow >= mapSize ||
            nextColumn < 0 || nextColumn >= mapSize) {
            cout << "You've reached the edge of the map.\n";
            continue;
        }
        const char tile = map[nextRow][nextColumn];
        if (tile == 'L' && !player.canEnterLake()) {
            cout << "The lake opens at trainer level 2. Explore the forest to earn XP.\n";
            continue;
        }
        row = nextRow;
        column = nextColumn;
        if (tile == 'C') {
            player.healTeam();
            cout << "Back at camp. Your team is fully healed.\n";
            continue;
        }

        const Habitat* habitat = nullptr;
        if (tile == 'F') habitat = &forest;
        else if (tile == 'L') habitat = &lake;
        else errors::badTile(tile);

        cout << "You entered the " << *habitat << ".\n";
        if (const auto* species = habitat->encounter()) {
            pokemon wild(species->name, species->type, 1, -1, species->hp, species->attack);
            const bool lakeWasOpen = player.canEnterLake();
            const bool won = battle(player, wild);
            if (!lakeWasOpen && player.canEnterLake()) {
                cout << "You reached level 2. The lake is now open!\n";
            }
            if (won && tile == 'L' && !player.hasBadge("Trail Badge")) {
                player.winGym("Trail Badge");
                cout << "Trail Badge earned! The camp champion is ready to challenge.\n";
            }
            if (player.partner()->getHp() == 0) {
                cout << player.partner()->getName()
                     << " fainted. You returned to camp and healed your team.\n";
                player.healTeam();
                row = camp;
                column = camp;
            }
            if (!cin) break;
        } else {
            cout << "No wild Pokemon appeared this time.\n";
        }
    }

    cout << "Thanks for exploring!\n";
}
#include "environment.h"
#include "errors.h"

#include <cstdlib> // Provides rand() (random integer generator) and srand() (sets random seed).
#include <iostream>
#include <utility> // Provides std::move to transfer strings without copying.

using namespace std;

const Species* roll(int chance, const Species list[], int count) {
    if (rand() % 100 >= chance) return nullptr;
    return &list[rand() % count];
}

// Function template: works with any pointer type T* to safely store it in a vector.
template <typename T>
T* keep(vector<T*>& objects, T* object) {
    try {
        objects.push_back(object); // Appends the pointer to the vector.
    } catch (...) {
        delete object; // Prevents memory leak if push_back fails.
        throw;
    }
    return object;
}

// Helper function to prompt the user for a potion tier and apply it.
bool chooseAndUsePotion(trainer& player) {
    cout << "Choose potion: (1) Normal 20%  (2) Super 50%  (3) Hyper 100%\n> ";
    string pick;
    if (!getline(cin, pick)) return false;

    int tier = 0;
    if (pick == "1") tier = 1;
    else if (pick == "2") tier = 2;
    else if (pick == "3") tier = 3;
    else {
        cout << "Invalid potion choice.\n";
        return false;
    }

    if (!player.usePotion(tier)) {
        cout << "You don't have a " << trainer::getPotionName(tier)
             << " or your partner is already at full/zero HP.\n";
        return false;
    }
    cout << trainer::getPotionName(tier) << " used! "
         << player.partner()->getName() << " now has "
         << player.partner()->getHp() << '/' << player.partner()->getMaxHp() << " HP.\n";
    return true;
}

Environment::Environment(unsigned seed) {
    srand(seed); // Initializes the random number generator with the given seed.
    makeMap(minSize);
}

void Environment::makeMap(int size) {
    mapSize = size;
    row = column = size / 2;
    for (int r = 0; r < size; ++r) {
        for (int c = 0; c < size; ++c) {
            map[r][c] = rand() % 2 == 0 ? 'F' : 'L';
        }
    }
    // Keep both habitats accessible directly from camp.
    const bool forestLeft = rand() % 2 == 0;
    map[row][column - 1] = forestLeft ? 'F' : 'L';
    map[row][column + 1] = forestLeft ? 'L' : 'F';
    map[row][column] = 'C';
}

ostream& operator<<(ostream& out, const Environment& game) {
    out << "\nMap\n";
    for (int r = 0; r < game.mapSize; ++r) {
        for (int c = 0; c < game.mapSize; ++c) {
            const char tile = game.map[r][c];
            if (r == game.row && c == game.column) out << '[' << tile << ']';
            else out << ' ' << tile << ' ';
        }
        out << '\n';
    }
    return out << "[ ] Your position | F Forest | L Lake | C Camp\n";
}

istream& operator>>(istream& in, Environment& game) {
    int size;
    if (in >> size) {
        if (size < Environment::minSize || size > Environment::maxSize) {
            in.setstate(ios::failbit); // Marks the input stream as failed if size is out of bounds.
        } else {
            game.makeMap(size);
        }
    }
    return in;
}

Environment::~Environment() {
    for (auto* t : trainers) delete t;
    for (auto* p : pokemons) delete p;
}

trainer* Environment::addTrainer(string name, int coins, int level) {
    auto* result = keep(trainers, new trainer(move(name), nextTrainerId, coins, level));
    ++nextTrainerId;
    return result;
}

pokemon* Environment::addPokemon(string name, string type, int level,
                                 int hp, int attack) {
    return keep(pokemons, new pokemon(move(name), move(type),
                                      level, -1, hp, attack));
}

bool Environment::battle(trainer& player, pokemon& wild, bool canCatch) {
    const auto& partner = *player.partner();
    if (canCatch) {
        cout << "A wild " << wild.getName() << " appeared!\n"
             << "To catch it, bring its HP to half or lower while it is still standing.\n";
    } else {
        cout << "The camp champion sends out " << wild.getName() << "!\n";
    }

    string action;
    while (partner.getHp() > 0) {
        cout << "\nYou: " << partner << "\nWild: " << wild
             << "\n(1) Attack  ";
        if (canCatch) cout << "(2) Throw Capture Ball  ";
        cout << "(3) Potion  (4) Leave\n> ";
        if (!getline(cin, action) || action == "4") return false;

        if (action == "1") {
            for (int i = 1; i <= pokemon::moveCount; ++i) {
                cout << i << ") " << partner.getMove(i) << '\n';
            }
            cout << "Choose a move, or Enter to go back.\n> ";
            if (!getline(cin, action)) return false;
            if (action.size() != 1 || action[0] < '1' || action[0] >= '1' + pokemon::moveCount) {
                if (!action.empty()) cout << "Choose a listed move.\n";
                continue;
            }
            player.strike(wild, action[0] - '0');
        } else if (action == "2" && canCatch) {
            if (wild.getHp() > wild.getMaxHp() / 2) {
                cout << "It is still too strong to catch.\n";
                continue;
            }
            if (!player.useBall()) {
                cout << "Your bag is out of Capture Balls. Buy more at camp.\n";
                continue;
            }
            auto* caught = addPokemon(wild.getName(), wild.getType(), wild.getLevel(),
                                      wild.getMaxHp(), wild.getAttack());
            caught->takeDamage(wild.getMaxHp() - wild.getHp());
            player.catchPokemon(*caught);
            player.addCoins(5);
            player.gainXp(25);
            cout << caught->getName() << " joined your team. You earned 5 coins and 25 XP.\n";
            return false;
        } else if (action == "3") {
            if (!chooseAndUsePotion(player)) {
                continue;
            }
        } else {
            cout << "Choose an action from the battle menu.\n";
            continue;
        }

        if (wild.getHp() == 0) {
            cout << wild.getName() << " died fighting for its life... RIP. Just kidding, it fainted!\n";
            player.addCoins(10);
            player.gainXp(25);
            cout << "You won the battle and earned 10 coins and 25 XP.\n";
            return true;
        }
        player.takeStrike(wild);
        if (partner.getHp() == 0) {
            cout << partner.getName() << " died fighting for its life... RIP. Just kidding, it fainted!\n";
        }
    }
    return false;
}

void Environment::play() {
    auto& player = *addTrainer("Explorer", 20);
    player.catchPokemon(*addPokemon("Pikachu", "electric", 1, 60, 14));

    const Forest forest;
    const Lake lake;
    const int camp = mapSize / 2;
    row = column = camp;

    cout << "Wildlife Trail\n"
         << "Earn 25 XP by catching or defeating wild Pokemon. Reach level 2 to unlock the lake.\n"
         << "Win a lake battle to earn the Trail Badge, then challenge the camp champion.\n"
         << "Camp heals your team and sells supplies.\n";

    string command;
    while (true) {
        cout << *this;
        player.showPartner(cout);
        player.showProgress();
        player.showItems();
        cout << "Move with w/a/s/d | t Team | p Potion | q Quit\n";
        if (map[row][column] == 'C') {
            cout << "g Challenge camp champion (requires the Trail Badge)\n";
            cout << "Camp shop: (1) Normal Potion " << trainer::getPotionPrice(1)
                 << "c | (2) Super Potion " << trainer::getPotionPrice(2)
                 << "c | (3) Hyper Potion " << trainer::getPotionPrice(3)
                 << "c | (c) Capture Ball " << trainer::captureBallPrice << "c\n";
            cout << "Camp actions: (r) Release Pokemon | (x) Trade with Camper\n";
        }
        cout << "> ";
        if (!getline(cin, command) || command == "q") break;

        int nextRow = row;
        int nextColumn = column;
        if (command == "w") --nextRow;
        else if (command == "s") ++nextRow;
        else if (command == "a") --nextColumn;
        else if (command == "d") ++nextColumn;
        else if (command == "t") {
            cout << player;
            cout << "Choose a partner by number (1-9), or press Enter to go back.\n> ";
            if (!getline(cin, command)) break;
            if (command.empty()) continue;

            // static_cast<size_t> converts the numeric digit ('1'-'9') to an unsigned vector index.
            if (command.size() != 1 || command[0] < '1' || command[0] > '9' ||
                !player.selectPartner(static_cast<size_t>(command[0] - '0'))) {
                cout << "Choose a listed Pokemon with HP remaining.\n";
            }
            continue;
        } else if (command == "p") {
            chooseAndUsePotion(player);
            continue;
        } else if ((command == "1" || command == "2" || command == "3") && map[row][column] == 'C') {
            int tier = command[0] - '0';
            cout << (player.buyPotion(tier)
                     ? string(trainer::getPotionName(tier)) + " added to your bag.\n"
                     : "Not enough coins.\n");
            continue;
        } else if (command == "r" && map[row][column] == 'C') {
            cout << player << "Enter exact name of Pokemon to release: ";
            string targetName;
            if (!getline(cin, targetName) || targetName.empty()) continue;
            if (player.partner() && player.partner()->getName() == targetName) {
                cout << "Switch your active partner first before releasing.\n";
            } else if (player.releasePokemon(targetName)) {
                cout << targetName << " was released back into the wild.\n";
            } else {
                cout << "Could not find " << targetName << " on your team.\n";
            }
            continue;
        } else if (command == "x" && map[row][column] == 'C') {
            trainer camper("Camper Leo", 99, 10, 1);
            auto* eevee = addPokemon("Eevee", "normal", 2, 55, 13);
            camper.catchPokemon(*eevee);
            cout << "Camper Leo offers " << *eevee << "\nEnter your Pokemon's name to trade: ";
            string myMon;
            if (!getline(cin, myMon) || myMon.empty()) continue;
            if (player.trade(camper, myMon, "Eevee")) {
                cout << "Trade successful! Eevee joined your team.\n";
            } else {
                cout << "Trade failed. Check the name and try again.\n";
            }
            continue;
        } else if (command == "g" && map[row][column] == 'C') {
            if (!player.hasBadge("Trail Badge")) {
                cout << "Earn the Trail Badge at the lake to challenge the champion.\n";
            } else if (player.hasBadge("Champion Badge")) {
                cout << "You already hold the Champion Badge.\n";
            } else {
                pokemon rival("Raichu", "electric", 3, -1, 70, 15);
                if (battle(player, rival, false)) {
                    player.winGym("Champion Badge");
                    player.addCoins(30);
                    cout << "Champion Badge earned! You received 30 bonus coins.\n";
                }
                if (player.partner()->getHp() == 0) {
                    player.healTeam();
                    cout << "Your partner fainted. Camp restored your team.\n";
                }
            }
            continue;
        } else if (command == "c" && map[row][column] == 'C') {
            cout << (player.buyCaptureBall() ? "Capture Ball added to your bag.\n" :
                          "You don't have enough coins for a Capture Ball.\n");
            continue;
        } else {
            cout << "Choose a command from the menu.\n";
            continue;
        }

        if (nextRow < 0 || nextRow >= mapSize ||
            nextColumn < 0 || nextColumn >= mapSize) {
            cout << "You've reached the edge of the map.\n";
            continue;
        }
        const char tile = map[nextRow][nextColumn];
        if (tile == 'L' && !player.canEnterLake()) {
            cout << "The lake opens at trainer level 2. Explore the forest to earn XP.\n";
            continue;
        }
        row = nextRow;
        column = nextColumn;
        if (tile == 'C') {
            player.healTeam();
            cout << "Back at camp. Your team is fully healed.\n";
            continue;
        }

        const Habitat* habitat = nullptr;
        if (tile == 'F') habitat = &forest;
        else if (tile == 'L') habitat = &lake;
        else errors::badTile(tile);

        cout << "You entered the " << *habitat << ".\n";
        if (const auto* species = habitat->encounter()) {
            pokemon wild(species->name, species->type, 1, -1, species->hp, species->attack);
            const bool lakeWasOpen = player.canEnterLake();
            const bool won = battle(player, wild);
            if (!lakeWasOpen && player.canEnterLake()) {
                cout << "You reached level 2. The lake is now open!\n";
            }
            if (won && tile == 'L' && !player.hasBadge("Trail Badge")) {
                player.winGym("Trail Badge");
                cout << "Trail Badge earned! The camp champion is ready to challenge.\n";
            }
            if (player.partner()->getHp() == 0) {
                cout << player.partner()->getName()
                     << " fainted. You returned to camp and healed your team.\n";
                player.healTeam();
                row = camp;
                column = camp;
            }
            if (!cin) break;
        } else {
            cout << "No wild Pokemon appeared this time.\n";
        }
    }

    cout << "Thanks for exploring!\n";
}