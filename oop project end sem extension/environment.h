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

#endif
