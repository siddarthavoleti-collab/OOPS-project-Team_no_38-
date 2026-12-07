#ifndef ENVIRONMENT_H
#define ENVIRONMENT_H

#include "trainer.h"

#include <ctime> // Provides std::time(nullptr), returning current time in seconds to seed random numbers.

class Environment {
public:
    // 'explicit' prevents accidental implicit conversion from an unsigned int to an Environment object.
    // static_cast<unsigned>(std::time(nullptr)) converts the time_t timestamp into an unsigned seed.
    explicit Environment(unsigned seed = static_cast<unsigned>(std::time(nullptr)));

    ~Environment(); // Frees all dynamically allocated trainer and pokemon pointers.
    Environment(const Environment&) = delete;
    Environment& operator=(const Environment&) = delete;

    trainer* addTrainer(std::string name, int coins = 0, int level = 1);
    pokemon* addPokemon(std::string name, std::string type = "normal", int level = 1,
                        int hp = 100, int attack = 20);
    void play();
    friend std::ostream& operator<<(std::ostream& out, const Environment& game);
    friend std::istream& operator>>(std::istream& in, Environment& game);

private:
    static constexpr int minSize = 3; // Compile-time constant for minimum grid dimension (3x3).
    static constexpr int maxSize = 7; // Compile-time constant for maximum grid dimension (7x7).
    char map[maxSize][maxSize];
    int mapSize;
    int row;
    int column;

    void makeMap(int size);
    bool battle(trainer& player, pokemon& wild, bool canCatch = true);

    std::vector<pokemon*> pokemons; // Dynamic array owning all created pokemon pointers.
    std::vector<trainer*> trainers; // Dynamic array owning all created trainer pointers.
    int nextTrainerId = 1;
};

struct Species {
    const char* name;
    const char* type;
    int hp;
    int attack;
};

// Forward declaration so Forest and Lake can call roll() (defined in environment.cpp).
const Species* roll(int chance, const Species list[], int count);

// Abstract base class for map habitats (Forest, Lake) using runtime polymorphism.
class Habitat {
public:
    virtual ~Habitat() = default; // Virtual destructor for safe polymorphic cleanup.
    virtual const Species* encounter() const = 0; // Pure virtual function overridden by each habitat.
    virtual const char* name() const = 0;

    friend std::ostream& operator<<(std::ostream& out, const Habitat& habitat) {
        return out << habitat.name() << " (" << habitat.chance << "% encounter chance)";
    }

    friend std::istream& operator>>(std::istream& in, Habitat& habitat) {
        int chance;
        if (in >> chance) {
            if (chance < 0 || chance > 100) in.setstate(std::ios::failbit); // Marks stream invalid if out of 0-100 range.
            else habitat.chance = chance;
        }
        return in;
    }

protected:
    int chance = 0; // Accessible to derived classes (Forest, Lake) but hidden from outside code.
};

class Forest : public Habitat {
public:
    Forest() { chance = 70; }
    const char* name() const override { return "Forest"; }

    const Species* encounter() const override {
        // 'static' keeps this lookup table in memory once instead of rebuilding it every call.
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