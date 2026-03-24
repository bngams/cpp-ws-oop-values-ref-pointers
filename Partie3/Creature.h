#ifndef CREATURE_H
#define CREATURE_H

#include <string>

class Creature {
private:
    std::string name;
    int hp;
    int attack;
    static int count; // Compteur commun à toutes les créatures

public:
    // Constructeur
    Creature(std::string name, int hp, int attack);

    // Constructeur par copie
    Creature(const Creature& other);

    // Destructeur
    ~Creature();

    // Getters
    std::string getName() const;
    int getHp() const;
    int getAttack() const;

    // Méthode statique pour obtenir le nombre de créatures
    static int getCount();

    // Méthode pour attaquer
    void attackTarget(Creature& target);

    // Méthode pour recevoir des dégâts
    void takeDamage(int damage);

    // Vérifie si la créature est vivante
    bool isAlive() const;
};

#endif
