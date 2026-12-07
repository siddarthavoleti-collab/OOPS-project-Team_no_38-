#ifndef TRAINER_H
#define TRAINER_H

#include "pokemon.h"

#include <vector>

class trainer {
public:
    trainer(std::string name, int id = 0, int coins = 0, int level = 1);
    trainer(const trainer&) = delete;
    trainer& operator=(const trainer&) = delete;

    bool catchPokemon(pokemon& p);
    bool releasePokemon(const std::string& name);
    pokemon* getPokemon(const std::string& name);
    const pokemon* getPokemon(const std::string& name) const;
    bool trade(trainer& other, const std::string& mine, const std::string& theirs);

    bool selectPartner(std::vector<pokemon*>::size_type position);
    const pokemon* partner() const;
    void strike(pokemon& target, int move = 1) const;
    void takeStrike(const pokemon& opponent);
    bool usePotion();
    void healTeam();
    void showPartner(std::ostream& out) const;

    static constexpr int potionPrice = 15;
    static constexpr int captureBallPrice = 5;

    bool useBall();
    void showItems() const;
    bool buyPotion();
    bool buyCaptureBall();
    bool canEnterLake() const;
    void addCoins(int amount);
    bool spendCoins(int amount);
    void winGym(std::string badge);
    bool hasBadge(const std::string& badge) const;
    void gainXp(int amount);
    void showProgress() const;
    friend std::ostream& operator<<(std::ostream& out, const trainer& t);
    friend std::istream& operator>>(std::istream& in, trainer& t);

private:
    bool buyItem(int& count, int price);
    pokemon* activePokemon();
    std::vector<pokemon*>::size_type findPokemon(const std::string& name) const;

    std::string name;
    int trainerId;
    int coins;
    int level;
    int xp = 0;
    std::vector<pokemon*> team; // Environment owns these objects.
    std::vector<pokemon*>::size_type active = 0;
    int balls;
    int potions;
    std::vector<std::string> badges;
};


#endif
