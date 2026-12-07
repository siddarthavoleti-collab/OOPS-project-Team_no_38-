#include "trainer.h"
#include "errors.h"

<<<<<<< HEAD
#include <algorithm> // Provides std::max, std::min, and std::find for searching vectors.
#include <iostream>
#include <limits>    // Provides std::numeric_limits<int>::max() to prevent integer overflow.
#include <utility>   // Provides std::swap (exchanges values) and std::move (transfers ownership without copying).

using namespace std;

trainer::trainer(string name, int id, int coins, int level) {
=======
#include <algorithm>
#include <iostream>
#include <limits>
#include <utility>

using namespace std;

trainer::trainer(string name, int id, int coins, int level)
{
>>>>>>> 02db15b4f8460bf6cac5a475e8082a428f4b2e5b
    if (coins < 0) errors::badCoins();
    this->name = name;
    trainerId = max(0, id);
    this->coins = coins;
    this->level = max(1, level);
    balls = 2;
<<<<<<< HEAD
    // Player starts with 2 Super Potions (50% heal) in their bag.
    bag.push_back(new SuperPotion()); // push_back appends a new element to the end of the vector.
    bag.push_back(new SuperPotion());
}

trainer::~trainer() {
    // Delete all polymorphic Potion objects owned by this trainer.
    for (Potion* p : bag) {
        delete p;
    }
}

Potion* trainer::createPotion(int tier) const {
    if (tier == 1) return new NormalPotion();
    if (tier == 2) return new SuperPotion();
    if (tier == 3) return new HyperPotion();
    return nullptr;
}

int trainer::getPotionPrice(int tier) {
    if (tier == 1) return 5;
    if (tier == 2) return 12;
    if (tier == 3) return 25;
    return 0;
}

const char* trainer::getPotionName(int tier) {
    if (tier == 1) return "Normal Potion";
    if (tier == 2) return "Super Potion";
    if (tier == 3) return "Hyper Potion";
    return "Unknown Potion";
}

int trainer::countPotions(int healPercent) const {
    int count = 0;
    for (const Potion* p : bag) {
        if (p->healPercent() == healPercent) ++count;
    }
    return count;
=======
    potions = 1;
>>>>>>> 02db15b4f8460bf6cac5a475e8082a428f4b2e5b
}

vector<pokemon*>::size_type trainer::findPokemon(const string& name) const {
    for (vector<pokemon*>::size_type i = 0; i < team.size(); ++i) {
        if (team[i]->getName() == name) return i;
    }
    return team.size();
}

bool trainer::catchPokemon(pokemon& p) {
    if (p.isOwned()) return false;
<<<<<<< HEAD
    team.push_back(&p); // Adds pointer to caught Pokemon at the end of the team vector.
=======
    team.push_back(&p);
>>>>>>> 02db15b4f8460bf6cac5a475e8082a428f4b2e5b
    p.ownerId = trainerId;
    return true;
}

bool trainer::releasePokemon(const string& name) {
    const auto index = findPokemon(name);
    if (index == team.size()) return false;
    team[index]->ownerId = -1;
<<<<<<< HEAD
    team.erase(team.begin() + index); // Removes the element at the given iterator position from the vector.
=======
    team.erase(team.begin() + index);
>>>>>>> 02db15b4f8460bf6cac5a475e8082a428f4b2e5b
    if (index < active) --active;
    if (active >= team.size()) active = 0;
    return true;
}

const pokemon* trainer::getPokemon(const string& name) const {
    const auto index = findPokemon(name);
    return index == team.size() ? nullptr : team[index];
}

pokemon* trainer::getPokemon(const string& name) {
    const auto index = findPokemon(name);
    return index == team.size() ? nullptr : team[index];
}

bool trainer::trade(trainer& other, const string& mine, const string& theirs) {
    const auto myIndex = findPokemon(mine);
    const auto theirIndex = other.findPokemon(theirs);
    if (&other == this || myIndex == team.size() || theirIndex == other.team.size()) {
        return false;
    }

<<<<<<< HEAD
    swap(team[myIndex], other.team[theirIndex]); // Exchanges the two pointers between trainers.
=======
    swap(team[myIndex], other.team[theirIndex]);
>>>>>>> 02db15b4f8460bf6cac5a475e8082a428f4b2e5b
    team[myIndex]->ownerId = trainerId;
    other.team[theirIndex]->ownerId = other.trainerId;
    return true;
}

bool trainer::selectPartner(vector<pokemon*>::size_type position) {
    if (position == 0 || position > team.size()) return false;
    if (team[position - 1]->getHp() == 0) return false;
    active = position - 1;
    return true;
}

const pokemon* trainer::partner() const {
<<<<<<< HEAD
    return team.empty() ? nullptr : team[active]; // empty() returns true if the vector has 0 elements.
=======
    return team.empty() ? nullptr : team[active];
>>>>>>> 02db15b4f8460bf6cac5a475e8082a428f4b2e5b
}

pokemon* trainer::activePokemon() {
    return team.empty() ? nullptr : team[active];
}

void trainer::strike(pokemon& target, int move) const {
    if (const auto* current = partner()) {
        target.takeDamage(current->damage(current->getMove(move), target.getName()));
    }
}

void trainer::takeStrike(const pokemon& opponent) {
    if (auto* current = activePokemon()) {
        current->takeDamage(opponent.damage("Strike", current->getName()));
    }
}

void trainer::healTeam() {
    for (auto* p : team) p->restoreHealth();
}

void trainer::showPartner(ostream& out) const {
    if (const auto* current = partner()) {
        out << "Partner: " << *current << '\n';
    }
}

<<<<<<< HEAD
bool trainer::usePotion(int tier) {
=======
bool trainer::usePotion() {
>>>>>>> 02db15b4f8460bf6cac5a475e8082a428f4b2e5b
    auto* current = activePokemon();
    if (!current || current->getHp() == 0 || current->getHp() == current->getMaxHp()) {
        return false;
    }
<<<<<<< HEAD

    int targetPercent = (tier == 1) ? 20 : (tier == 2) ? 50 : (tier == 3) ? 100 : 0;
    if (targetPercent == 0) return false;

    for (vector<Potion*>::size_type i = 0; i < bag.size(); ++i) {
        if (bag[i]->healPercent() == targetPercent) {
            bag[i]->apply(*current);    // Polymorphic call: applies 20%, 50%, or 100% healing.
            delete bag[i];              // Free heap memory of the consumed potion.
            bag.erase(bag.begin() + i); // Remove the spent pointer from the bag vector.
            return true;
        }
    }
    return false;
=======
    if (potions == 0) return false;
    --potions;
    current->heal(20);
    return true;
>>>>>>> 02db15b4f8460bf6cac5a475e8082a428f4b2e5b
}

bool trainer::useBall() {
    if (balls == 0) return false;
    --balls;
    return true;
}

void trainer::showItems() const {
<<<<<<< HEAD
    cout << "Bag: " << balls << (balls == 1 ? " Capture Ball | " : " Capture Balls | ")
         << "Potions: " << countPotions(20) << " Normal (20%), "
         << countPotions(50) << " Super (50%), "
         << countPotions(100) << " Hyper (100%)\n";
}

bool trainer::buyPotion(int tier) {
    int price = getPotionPrice(tier);
    if (price == 0) return false;
    Potion* newPotion = createPotion(tier);
    if (!newPotion) return false;

    if (!spendCoins(price)) {
        delete newPotion; // Clean up allocated object if purchase fails.
        return false;
    }
    bag.push_back(newPotion); // Store the newly purchased polymorphic Potion in the bag.
    return true;
}

bool trainer::buyCaptureBall() {
    if (balls == numeric_limits<int>::max() || !spendCoins(captureBallPrice)) return false;
    ++balls;
    return true;
=======
    cout << "Bag: " << balls << (balls == 1 ? " Capture Ball, " : " Capture Balls, ") << potions << (potions == 1 ? " Potion\n" : " Potions\n");
}

bool trainer::buyItem(int& count, int price) {
    if (count == numeric_limits<int>::max() || !spendCoins(price)) return false;
    ++count;
    return true;
}

bool trainer::buyPotion() {
    return buyItem(potions, potionPrice);
}

bool trainer::buyCaptureBall() {
    return buyItem(balls, captureBallPrice);
>>>>>>> 02db15b4f8460bf6cac5a475e8082a428f4b2e5b
}

bool trainer::canEnterLake() const {
    return level >= 2;
}

void trainer::addCoins(int amount) {
    if (amount > numeric_limits<int>::max() - coins) coins = numeric_limits<int>::max();
    else if (amount > 0) coins += amount;
}

bool trainer::spendCoins(int amount) {
    if (amount <= 0 || amount > coins) return false;
    coins -= amount;
    return true;
}

void trainer::winGym(string badge) {
<<<<<<< HEAD
    if (!hasBadge(badge)) badges.push_back(move(badge)); // move() transfers the string without copying.
}

bool trainer::hasBadge(const string& badge) const {
    // std::find searches from badges.begin() to badges.end() for a matching badge string.
=======
    if (!hasBadge(badge)) badges.push_back(move(badge));
}

bool trainer::hasBadge(const string& badge) const {
>>>>>>> 02db15b4f8460bf6cac5a475e8082a428f4b2e5b
    return find(badges.begin(), badges.end(), badge) != badges.end();
}

void trainer::gainXp(int amount) {
    if (amount <= 0) return;
    const int total = xp + amount % 100;
    const int gained = amount / 100 + total / 100;
    level += min(gained, numeric_limits<int>::max() - level);
    xp = total % 100;
}

void trainer::showProgress() const {
    cout << "Trainer level " << level << " | XP " << xp << "/100 | Coins " << coins;
    if (hasBadge("Champion Badge")) {
        cout << " | Champion Badge earned";
    } else if (hasBadge("Trail Badge")) {
        cout << " | Trail Badge earned | Next goal: Beat the camp champion";
    } else if (canEnterLake()) {
        cout << " | Next goal: Win a lake battle for the Trail Badge";
    } else {
        cout << " | Next goal: Reach level 2 to unlock the lake";
    }
    cout << '\n';
}

ostream& operator<<(ostream& out, const trainer& t) {
    out << t.name << " (trainer " << t.trainerId << ") | " << t.coins << " coins\n";
    for (vector<pokemon*>::size_type i = 0; i < t.team.size(); ++i) {
        out << "  " << i + 1 << ". " << *t.team[i];
        if (i == t.active) out << " [partner]";
        out << '\n';
    }
    return out;
}

istream& operator>>(istream& in, trainer& t) {
    string name;
    int coins;
    if (in >> name >> coins) {
        if (coins < 0) errors::badCoins();
        t.name = name;
        t.coins = coins;
    }
    return in;
<<<<<<< HEAD
}
=======
}
>>>>>>> 02db15b4f8460bf6cac5a475e8082a428f4b2e5b
