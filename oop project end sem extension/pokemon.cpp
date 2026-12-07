#include "pokemon.h"
#include "errors.h"

<<<<<<< HEAD
#include <algorithm> // Provides std::max() to enforce minimum values like level >= 1.
#include <limits>    // Provides std::numeric_limits<int>::max() to check for integer overflow.
=======
#include <algorithm>
#include <limits>
>>>>>>> 02db15b4f8460bf6cac5a475e8082a428f4b2e5b

using namespace std;

pokemon::pokemon(string name, string type, int level, int ownerId,
                 int hp, int attack)
{
    if (hp <= 0) errors::badHp();
    this->name = name;
    this->type = type;
<<<<<<< HEAD
    this->level = max(1, level); // Ensures level is at least 1.
    this->ownerId = ownerId;
    maxHp = hp;
    this->hp = hp;
    this->attack = max(1, attack); // Ensures attack is at least 1.
=======
    this->level = max(1, level);
    this->ownerId = ownerId;
    maxHp = hp;
    this->hp = hp;
    this->attack = max(1, attack);
>>>>>>> 02db15b4f8460bf6cac5a475e8082a428f4b2e5b
    setMoves();
}

const string& pokemon::getName() const { return name; }
const string& pokemon::getType() const { return type; }
int pokemon::getLevel() const { return level; }
int pokemon::getHp() const { return hp; }
int pokemon::getMaxHp() const { return maxHp; }
int pokemon::getAttack() const { return attack; }
int pokemon::getOwner() const { return ownerId; }
bool pokemon::isOwned() const { return ownerId != -1; }

void pokemon::setMoves() {
    moves[0] = "Strike";
    moves[1] = "Quick Attack";
    if (type == "electric") {
        moves[2] = "Spark"; moves[3] = "Thunderbolt";
    } else if (type == "fire") {
        moves[2] = "Ember"; moves[3] = "Flame Burst";
    } else if (type == "water") {
        moves[2] = "Water Gun"; moves[3] = "Bubble Beam";
    } else if (type == "grass") {
        moves[2] = "Vine Whip"; moves[3] = "Razor Leaf";
    } else if (type == "bird") {
        moves[2] = "Gust"; moves[3] = "Wing Attack";
    } else if (type == "bug") {
        moves[2] = "Bug Bite"; moves[3] = "Pin Missile";
    } else {
        moves[2] = "Headbutt"; moves[3] = "Body Slam";
    }
}

const string& pokemon::getMove(int number) const {
<<<<<<< HEAD
    static const string empty; // Persists in memory so returning a const reference is safe.
=======
    static const string empty;
>>>>>>> 02db15b4f8460bf6cac5a475e8082a428f4b2e5b
    if (number < 1 || number > moveCount) return empty;
    return moves[number - 1];
}

int pokemon::damage(const string& move, const string& target) const {
    if (hp == 0) return 0;
    const int bonus[] = {0, -3, 2, 4};
    for (int i = 0; i < moveCount; ++i) {
        if (move == moves[i]) {
            cout << name << " used " << move << " on " << target << ".\n";
<<<<<<< HEAD
            // Guard against signed integer overflow before adding the move bonus.
=======
>>>>>>> 02db15b4f8460bf6cac5a475e8082a428f4b2e5b
            if (bonus[i] > 0 && attack > numeric_limits<int>::max() - bonus[i]) {
                return numeric_limits<int>::max();
            }
            return max(1, attack + bonus[i]);
        }
    }
    return 0;
}

void pokemon::takeDamage(int damage) {
    if (damage >= hp) hp = 0;
    else if (damage > 0) hp -= damage;
}

void pokemon::heal(int amount) {
    if (amount >= maxHp - hp) hp = maxHp;
    else if (amount > 0) hp += amount;
}

void pokemon::restoreHealth() {
    hp = maxHp;
}

ostream& operator<<(ostream& out, const pokemon& p) {
    out << p.name << " (" << p.type << ", level " << p.level << ")"
        << " | HP " << p.hp << '/' << p.maxHp << " | Attack " << p.attack << " | Moves: ";
    for (int i = 0; i < pokemon::moveCount; ++i) {
        if (i > 0) out << ", ";
        out << p.moves[i];
    }
    return out;
}

istream& operator>>(istream& in, pokemon& p) {
    string name;
    string type;
    int level, hp, attack;
    if (in >> name >> type >> level >> hp >> attack) {
        if (hp <= 0) errors::badHp();
        if (level < 1 || attack < 1) {
<<<<<<< HEAD
            in.setstate(ios::failbit); // Marks input stream as failed if level or attack is invalid.
=======
            in.setstate(ios::failbit);
>>>>>>> 02db15b4f8460bf6cac5a475e8082a428f4b2e5b
        } else {
            p.name = name;
            p.type = type;
            p.level = level;
            p.hp = hp;
            p.maxHp = hp;
            p.attack = attack;
            p.setMoves();
        }
    }
    return in;
<<<<<<< HEAD
}
=======
}
>>>>>>> 02db15b4f8460bf6cac5a475e8082a428f4b2e5b
