#ifndef POKEMON_H
#define POKEMON_H

#include <iostream>
#include <string>

class trainer;

class pokemon {
public:
    pokemon(std::string name, std::string type = "normal", int level = 1,
            int ownerId = -1, int hp = 100, int attack = 20);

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
    static constexpr int moveCount = 4;
    friend std::ostream& operator<<(std::ostream& out, const pokemon& p);
    friend std::istream& operator>>(std::istream& in, pokemon& p);

private:
    friend class trainer; // Only trainer operations may change team ownership.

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


#endif
