#ifndef POKEMON_H
#define POKEMON_H

#include <iostream>
#include <string>

<<<<<<< HEAD
class trainer; // Forward declaration so pokemon can declare trainer as a friend class.
=======
class trainer;
>>>>>>> 02db15b4f8460bf6cac5a475e8082a428f4b2e5b

class pokemon {
public:
    pokemon(std::string name, std::string type = "normal", int level = 1,
            int ownerId = -1, int hp = 100, int attack = 20);

<<<<<<< HEAD
    // '= delete' prevents accidental copying of a Pokemon object (each Pokemon is unique).
=======
>>>>>>> 02db15b4f8460bf6cac5a475e8082a428f4b2e5b
    pokemon(const pokemon&) = delete;
    pokemon& operator=(const pokemon&) = delete;

    const std::string& getName() const;
    const std::string& getType() const;
    int getLevel() const;
    int getHp() const;
    int getMaxHp() const;
    int getAttack() const;
    int getOwner() const;
    bool isOwned() const;

    int damage(const std::string& move, const std::string& target) const;
    void takeDamage(int damage);
    void heal(int amount);
    void restoreHealth();
    const std::string& getMove(int number) const;
<<<<<<< HEAD

    // 'static constexpr' defines a compile-time constant shared across all pokemon objects.
    static constexpr int moveCount = 4;

    // 'friend' grants non-member stream operators direct access to private fields.
=======
    static constexpr int moveCount = 4;
>>>>>>> 02db15b4f8460bf6cac5a475e8082a428f4b2e5b
    friend std::ostream& operator<<(std::ostream& out, const pokemon& p);
    friend std::istream& operator>>(std::istream& in, pokemon& p);

private:
<<<<<<< HEAD
    friend class trainer; // Allows trainer methods to update ownerId when catching/trading/releasing.
=======
    friend class trainer; // Only trainer operations may change team ownership.
>>>>>>> 02db15b4f8460bf6cac5a475e8082a428f4b2e5b

    std::string name;
    std::string type;
    int level;
    int ownerId;
    int maxHp;
    int hp;
    int attack;
    void setMoves();
    std::string moves[moveCount];
};

<<<<<<< HEAD
#endif
=======

#endif
>>>>>>> 02db15b4f8460bf6cac5a475e8082a428f4b2e5b
