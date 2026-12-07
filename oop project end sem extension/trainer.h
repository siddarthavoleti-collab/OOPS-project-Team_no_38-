#ifndef TRAINER_H
#define TRAINER_H

#include "pokemon.h"

<<<<<<< HEAD
#include <vector> // Dynamic array container used to store the trainer's Pokemon, potions, and badges.

// Abstract base class demonstrating runtime polymorphism for different potion tiers.
class Potion {
public:
    virtual ~Potion() = default; // Virtual destructor ensures derived destructors run when deleted via Potion*.
    virtual const char* name() const = 0; // Pure virtual function (= 0) makes Potion an abstract class.
    virtual int healPercent() const = 0;
    virtual int price() const = 0;

    // Shared healing logic inherited by all derived potion classes.
    void apply(pokemon& target) const {
        int amount = (target.getMaxHp() * healPercent()) / 100;
        if (amount < 1) amount = 1; // Guarantee at least 1 HP healed on low-HP Pokemon.
        target.heal(amount);
    }
};

class NormalPotion : public Potion {
public:
    // 'override' verifies at compile time that this matches a virtual function in Potion.
    const char* name() const override { return "Normal Potion"; }
    int healPercent() const override { return 20; }
    int price() const override { return 5; }
};

class SuperPotion : public Potion {
public:
    const char* name() const override { return "Super Potion"; }
    int healPercent() const override { return 50; }
    int price() const override { return 12; }
};

class HyperPotion : public Potion {
public:
    const char* name() const override { return "Hyper Potion"; }
    int healPercent() const override { return 100; }
    int price() const override { return 25; }
};
=======
#include <vector>
>>>>>>> 02db15b4f8460bf6cac5a475e8082a428f4b2e5b

class trainer {
public:
    trainer(std::string name, int id = 0, int coins = 0, int level = 1);
<<<<<<< HEAD
    ~trainer(); // Frees dynamically allocated Potion objects in the bag.

    // '= delete' disables copying so two trainers never accidentally share raw Potion pointers.
=======
>>>>>>> 02db15b4f8460bf6cac5a475e8082a428f4b2e5b
    trainer(const trainer&) = delete;
    trainer& operator=(const trainer&) = delete;

    bool catchPokemon(pokemon& p);
    bool releasePokemon(const std::string& name);
    pokemon* getPokemon(const std::string& name);
    const pokemon* getPokemon(const std::string& name) const;
    bool trade(trainer& other, const std::string& mine, const std::string& theirs);

<<<<<<< HEAD
    // size_type is the unsigned integer index type used by std::vector.
=======
>>>>>>> 02db15b4f8460bf6cac5a475e8082a428f4b2e5b
    bool selectPartner(std::vector<pokemon*>::size_type position);
    const pokemon* partner() const;
    void strike(pokemon& target, int move = 1) const;
    void takeStrike(const pokemon& opponent);
<<<<<<< HEAD
    bool usePotion(int tier); // tier: 1 = Normal, 2 = Super, 3 = Hyper
    void healTeam();
    void showPartner(std::ostream& out) const;

    static constexpr int captureBallPrice = 5; // Compile-time constant shared by all trainers.
    static int getPotionPrice(int tier);       // 'static' allows calling without a trainer object.
    static const char* getPotionName(int tier);

    bool useBall();
    void showItems() const;
    bool buyPotion(int tier); // tier: 1 = Normal, 2 = Super, 3 = Hyper
=======
    bool usePotion();
    void healTeam();
    void showPartner(std::ostream& out) const;

    static constexpr int potionPrice = 15;
    static constexpr int captureBallPrice = 5;

    bool useBall();
    void showItems() const;
    bool buyPotion();
>>>>>>> 02db15b4f8460bf6cac5a475e8082a428f4b2e5b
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
<<<<<<< HEAD
    Potion* createPotion(int tier) const;
    int countPotions(int healPercent) const;
=======
    bool buyItem(int& count, int price);
>>>>>>> 02db15b4f8460bf6cac5a475e8082a428f4b2e5b
    pokemon* activePokemon();
    std::vector<pokemon*>::size_type findPokemon(const std::string& name) const;

    std::string name;
    int trainerId;
    int coins;
    int level;
    int xp = 0;
<<<<<<< HEAD
    std::vector<pokemon*> team;      // Dynamic array of pointers; Environment owns these Pokemon objects.
    std::vector<pokemon*>::size_type active = 0;
    int balls;
    std::vector<Potion*> bag;        // Dynamic array storing polymorphic Potion pointers owned by trainer.
    std::vector<std::string> badges; // Dynamic array storing earned badge names.
};

#endif
=======
    std::vector<pokemon*> team; // Environment owns these objects.
    std::vector<pokemon*>::size_type active = 0;
    int balls;
    int potions;
    std::vector<std::string> badges;
};


#endif
>>>>>>> 02db15b4f8460bf6cac5a475e8082a428f4b2e5b
