#ifndef HEROS_H
#define HEROS_H

#include <string>
#include "Creature.h"

class Heros {
private:
    std::string name;
    int hp;
    int attack;

public:
    // Constructeur
    Heros(std::string name, int hp, int attack);

    // Destructeur
    ~Heros();

    // Getters
    std::string getName() const;
    int getHp() const;
    int getAttack() const;

    // Méthode pour attaquer
    void attackTarget(Creature& target);

    // Méthode pour recevoir des dégâts
    void takeDamage(int damage);

    // Vérifie si le héros est vivant
    bool isAlive() const;
};

#endif
