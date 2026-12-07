#include "trainer.h"
#include "errors.h"

#include <algorithm>
#include <iostream>
#include <limits>
#include <utility>

using namespace std;

trainer::trainer(string name, int id, int coins, int level)
{
    if (coins < 0) errors::badCoins();
    this->name = name;
    trainerId = max(0, id);
    this->coins = coins;
    this->level = max(1, level);
    balls = 2;
    potions = 1;
}

vector<pokemon*>::size_type trainer::findPokemon(const string& name) const {
    for (vector<pokemon*>::size_type i = 0; i < team.size(); ++i) {
        if (team[i]->getName() == name) return i;
    }
    return team.size();
}

bool trainer::catchPokemon(pokemon& p) {
    if (p.isOwned()) return false;
    team.push_back(&p);
    p.ownerId = trainerId;
    return true;
}

bool trainer::releasePokemon(const string& name) {
    const auto index = findPokemon(name);
    if (index == team.size()) return false;
    team[index]->ownerId = -1;
    team.erase(team.begin() + index);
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

    swap(team[myIndex], other.team[theirIndex]);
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
    return team.empty() ? nullptr : team[active];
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

bool trainer::usePotion() {
    auto* current = activePokemon();
    if (!current || current->getHp() == 0 || current->getHp() == current->getMaxHp()) {
        return false;
    }
    if (potions == 0) return false;
    --potions;
    current->heal(20);
    return true;
}

bool trainer::useBall() {
    if (balls == 0) return false;
    --balls;
    return true;
}

void trainer::showItems() const {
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
    if (!hasBadge(badge)) badges.push_back(move(badge));
}

bool trainer::hasBadge(const string& badge) const {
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
}
