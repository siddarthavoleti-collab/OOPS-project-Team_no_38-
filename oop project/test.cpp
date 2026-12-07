#include "environment.h"
#include "errors.h"

#include <exception>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace std;

namespace {
class Tests {
public:
    void check(const char* name, bool ok) {
        cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
        if (ok) ++passed;
        else ++failed;
    }

    int result() const {
        cout << "\n" << passed << " passed, " << failed << " failed\n";
        return failed == 0 ? 0 : 1;
    }

private:
    int passed = 0;
    int failed = 0;
};

class Redirect {
public:
    Redirect(ios& stream, streambuf* buffer) {
        this->stream = &stream;
        old = stream.rdbuf(buffer);
    }

    ~Redirect() { stream->rdbuf(old); }

    Redirect(const Redirect&) = delete;
    Redirect& operator=(const Redirect&) = delete;

private:
    ios* stream;
    streambuf* old;
};

bool shows(const string& text, const char* part) {
    return text.find(part) != string::npos;
}

int runTests() {
    Tests test;
    Environment game(42);
    auto& ash = *game.addTrainer("Ash", 20);
    auto& kai = *game.addTrainer("Kai");
    auto& p = *game.addPokemon("Pikachu", "electric", 1, 60, 14);
    auto& q = *game.addPokemon("Pidgey", "bird", 2, 36, 7);

    cout << "Wildlife Trail self-test\n\nPokemon\n";
    test.check("addPokemon, getName, getType, getLevel",
               p.getName() == "Pikachu" && p.getType() == "electric" && q.getLevel() == 2);
    test.check("getHp, getMaxHp, getAttack",
               p.getHp() == 60 && p.getMaxHp() == 60 && p.getAttack() == 14);
    test.check("getOwner and isOwned start unowned", p.getOwner() == -1 && !p.isOwned());
    test.check("damage rejects an unknown move", p.damage("Unknown", "Pidgey") == 0);
    test.check("damage returns the attack value", p.damage("Strike", "Pidgey") == 14);
    p.takeDamage(500);
    test.check("takeDamage stops at zero HP", p.getHp() == 0);
    p.heal(500);
    test.check("heal stops at maximum HP", p.getHp() == 60);
    p.takeDamage(4);
    p.restoreHealth();
    test.check("restoreHealth fills HP", p.getHp() == 60);
    ostringstream pokemonOut;
    pokemonOut << p << q;
    test.check("Pokemon operator<< lists all four moves",
               shows(pokemonOut.str(), "Pikachu") && shows(pokemonOut.str(), "Pidgey") &&
               shows(pokemonOut.str(), "Strike, Quick Attack, Spark, Thunderbolt"));

    cout << "\nTeam and battle\n";
    test.check("addTrainer and catchPokemon assign ownership",
               ash.catchPokemon(p) && p.isOwned() && p.getOwner() > 0);
    test.check("catchPokemon rejects a Pokemon already on a team", !kai.catchPokemon(p));
    test.check("catchPokemon adds a second partner", ash.catchPokemon(q));
    const trainer& team = ash;
    test.check("getPokemon finds members in both overloads",
               team.getPokemon("Pikachu") == &p && ash.getPokemon("Pidgey") == &q &&
               ash.getPokemon("Missing") == nullptr);
    test.check("selectPartner and partner pick a listed member",
               ash.selectPartner(2) && ash.partner() == &q && !ash.selectPartner(0));
    ash.strike(p);
    test.check("strike deals the active partner's attack", p.getHp() == 53);
    ash.takeStrike(p);
    test.check("takeStrike deals damage to the active partner", q.getHp() == 22);
    ash.healTeam();
    test.check("healTeam restores both Pokemon", p.getHp() == 60 && q.getHp() == 36);
    test.check("releasePokemon removes ownership", ash.releasePokemon("Pidgey") && !q.isOwned());
    test.check("releasePokemon reports a missing member", !ash.releasePokemon("Pidgey"));
    kai.catchPokemon(q);
    test.check("trade swaps members and changes owners",
               ash.trade(kai, "Pikachu", "Pidgey") && ash.partner() == &q &&
               kai.partner() == &p && p.getOwner() != q.getOwner());
    test.check("trade rejects a missing member", !ash.trade(kai, "Missing", "Pikachu"));
    ostringstream teamOut;
    ash.showPartner(teamOut);
    teamOut << ash << kai;
    test.check("showPartner and trainer operator<<",
               shows(teamOut.str(), "Partner: Pidgey") &&
               shows(teamOut.str(), "Ash") && shows(teamOut.str(), "Kai"));

    cout << "\nInventory and progression\n";
    test.check("useBall counts down and reports an empty bag",
               ash.useBall() && ash.useBall() && !ash.useBall());
    test.check("buyCaptureBall adds a usable ball", ash.buyCaptureBall() && ash.useBall());
    test.check("buyPotion spends remaining coins", ash.buyPotion() && !ash.buyPotion());
    test.check("usePotion preserves stock when HP is full", !ash.usePotion());
    q.takeDamage(25);
    test.check("usePotion restores up to 20 HP", ash.usePotion() && q.getHp() == 31);
    test.check("usePotion consumes stock", ash.usePotion() && q.getHp() == 36);
    q.takeDamage(1);
    test.check("usePotion reports an empty bag", !ash.usePotion());
    ash.addCoins(6);
    test.check("addCoins and spendCoins enforce the balance",
               !ash.spendCoins(0) && ash.spendCoins(6) && !ash.spendCoins(1));
    ash.gainXp(99);
    test.check("gainXp and canEnterLake keep the lake locked before level 2", !ash.canEnterLake());
    ash.gainXp(1);
    test.check("gainXp and canEnterLake unlock the lake at level 2", ash.canEnterLake());
    ash.winGym("Trail Badge");
    ash.winGym("Trail Badge");
    test.check("winGym and hasBadge record the earned badge",
               ash.hasBadge("Trail Badge") && !ash.hasBadge("Champion Badge"));
    ostringstream status;
    {
        Redirect output(cout, status.rdbuf());
        ash.showItems();
        ash.showProgress();
    }
    test.check("showItems prints current inventory", shows(status.str(), "0 Capture Balls, 0 Potions"));
    test.check("showProgress prints current level and goal",
               shows(status.str(), "Trainer level 2") && shows(status.str(), "Beat the camp champion"));

    cout << "\nGame loop and exceptions\n";
    pokemon inputPokemon("Sample");
    istringstream pokemonData("Charmander fire 5 39 12");
    pokemonData >> inputPokemon;
    test.check("Pokemon operator>> loads stats and fire moves",
               inputPokemon.getName() == "Charmander" && inputPokemon.getHp() == 39 &&
               inputPokemon.getMove(3) == "Ember" && inputPokemon.getMove(4) == "Flame Burst");
    test.check("getMove rejects invalid indices and type moves change damage",
               inputPokemon.getMove(0).empty() &&
               inputPokemon.damage(inputPokemon.getMove(4), "Pidgey") == 16);
    istringstream trainerData("Camper 12");
    trainerData >> ash;
    ostringstream trainerOut;
    trainerOut << ash;
    test.check("Trainer operator>> loads name and coins",
               shows(trainerOut.str(), "Camper") && shows(trainerOut.str(), "12 coins"));

    istringstream badSize("8");
    badSize >> game;
    test.check("Environment operator>> rejects size 8", badSize.fail());
    istringstream size("5");
    size >> game;
    ostringstream mapOut;
    mapOut << game;
    test.check("Environment stream operators build and display a 5x5 map",
               !size.fail() && shows(mapOut.str(), "[C]") &&
               shows(mapOut.str(), " F ") && shows(mapOut.str(), " L "));
    const string lakeMove = shows(mapOut.str(), "[C] L ") ? "d" : "a";
    istringstream commands(lakeMove + "\ng\nc\nt\n0\nq\n");
    ostringstream session;
    {
        Redirect input(cin, commands.rdbuf());
        Redirect output(cout, session.rdbuf());
        game.play();
    }
    test.check("play renders the map and guards the lake", shows(session.str(), "The lake opens at trainer level 2"));
    test.check("play guards the champion", shows(session.str(), "Earn the Trail Badge at the lake"));
    test.check("play handles shop, invalid team selection and quit",
               shows(session.str(), "Capture Ball added") &&
               shows(session.str(), "Choose a listed") &&
               shows(session.str(), "Thanks for exploring"));
    try {
        game.addPokemon("Invalid", "normal", 1, 0);
        test.check("badHp rejects zero starting HP", false);
    } catch (const invalid_argument& error) {
        test.check("badHp rejects zero starting HP", shows(error.what(), "Maximum HP"));
    }
    try {
        game.addTrainer("Invalid", -1);
        test.check("badCoins rejects negative starting coins", false);
    } catch (const invalid_argument& error) {
        test.check("badCoins rejects negative starting coins", shows(error.what(), "Starting coins"));
    }
    try {
        errors::badTile('X');
        test.check("badTile reports the unknown tile", false);
    } catch (const logic_error& error) {
        test.check("badTile reports the unknown tile", shows(error.what(), "tile: X"));
    }
    return test.result();
}
}

int main(int argc, char* argv[]) {
    try {
        string choice;
        if (argc == 2 && string(argv[1]) == "--test") {
            choice = "2";
        } else if (argc == 1) {
            while (true) {
                cout << "Wildlife Trail\n1) Play game\n2) Test game functions\nq) Quit\n> ";
                if (!getline(cin, choice) || choice == "q") return 0;
                if (choice == "1" || choice == "2") break;
                cout << "Choose 1, 2, or q.\n";
            }
        } else {
            cerr << "Usage: wildlife-trail [--test]\n";
            return 1;
        }

        if (choice == "2") {
            pokemon sample("Pikachu", "electric", 1, -1, 60, 14);
            cout << "Getter demo: " << sample.getName() << " | type " << sample.getType()
                 << " | level " << sample.getLevel() << " | HP " << sample.getHp()
                 << '/' << sample.getMaxHp() << " | attack " << sample.getAttack()
                 << " | owner " << sample.getOwner() << " | first move " << sample.getMove(1)
                 << "\n\n";
            return runTests();
        }

        Environment game;
        string line;
        while (true) {
            cout << "Map size (3 to 7): ";
            if (!getline(cin, line)) return 0;
            istringstream input(line);
            int size;
            char extra;
            if ((input >> size) && !(input >> extra)) {
                istringstream sizeInput(line);
                if (sizeInput >> game) break;
            }
            cout << "Enter a whole number from 3 to 7.\n";
        }
        game.play();
    } catch (const exception& error) {
        cerr << error.what() << '\n';
        return 1;
    }
}
