#ifndef ENVIRONMENT_H
#define ENVIRONMENT_H

#include "trainer.h"

#include <ctime>

class Environment {
public:
    explicit Environment(unsigned seed = static_cast<unsigned>(std::time(nullptr)));

    ~Environment();
    Environment(const Environment&) = delete;
    Environment& operator=(const Environment&) = delete;

    trainer* addTrainer(std::string name, int coins = 0, int level = 1);
    pokemon* addPokemon(std::string name, std::string type = "normal", int level = 1,
                        int hp = 100, int attack = 20);
    void play();
    friend std::ostream& operator<<(std::ostream& out, const Environment& game);
    friend std::istream& operator>>(std::istream& in, Environment& game);

private:
    static constexpr int minSize = 3;
    static constexpr int maxSize = 7;
    char map[maxSize][maxSize];
    int mapSize;
    int row;
    int column;

    void makeMap(int size);
    bool battle(trainer& player, pokemon& wild, bool canCatch = true);

    std::vector<pokemon*> pokemons;
    std::vector<trainer*> trainers;
    int nextTrainerId = 1;
};


struct Species {
    const char* name;
    const char* type;
    int hp;
    int attack;
};


class Habitat {
public:
    virtual ~Habitat() = default;
    virtual const Species* encounter() const = 0;
    virtual const char* name() const = 0;

    friend ostream& operator<<(ostream& out, const Habitat& habitat) {
        return out << habitat.name() << " (" << habitat.chance << "% encounter chance)";
    }

    friend istream& operator>>(istream& in, Habitat& habitat) {
        int chance;
        if (in >> chance) {
            if (chance < 0 || chance > 100) in.setstate(ios::failbit);
            else habitat.chance = chance;
        }
        return in;
    }

protected:
    int chance = 0;
};

class Forest : public Habitat {
public:
    Forest() { chance = 70; }
    const char* name() const override { return "Forest"; }

    const Species* encounter() const override {
        static const Species list[] = {
            {"Caterpie", "bug", 30, 5},
            {"Pidgey", "bird", 36, 7},
            {"Oddish", "grass", 40, 8}
        };
        return roll(chance, list, 3);
    }
};

class Lake : public Habitat {
public:
    Lake() { chance = 45; }
    const char* name() const override { return "Lake"; }

    const Species* encounter() const override {
        static const Species list[] = {
            {"Poliwag", "water", 44, 9},
            {"Psyduck", "water", 48, 10}
        };
        return roll(chance, list, 2);
    }
};
#endif
