#include "Creature.h"
#include <iostream>

// Initialisation de la variable statique
int Creature::count = 0;

// Constructeur
Creature::Creature(std::string name, int hp, int attack) : name(name), hp(hp), attack(attack) {
    count++; // Incrémente le compteur
    std::cout << "A creature has been created (" << name << ")" << std::endl;
}

// Constructeur par copie
Creature::Creature(const Creature& other) : name(other.name), hp(other.hp), attack(other.attack) {
    count++; // Incrémente le compteur
    std::cout << "A creature has been copied (" << name << ")" << std::endl;
}

// Destructeur
Creature::~Creature() {
    count--; // Décrémente le compteur
    std::cout << "A creature has been destroyed (" << name << ")" << std::endl;
}

// Getters
std::string Creature::getName() const {
    return name;
}

int Creature::getHp() const {
    return hp;
}

int Creature::getAttack() const {
    return attack;
}

// Méthode statique pour obtenir le compteur
int Creature::getCount() {
    return count;
}

// Méthode pour attaquer
void Creature::attackTarget(Creature& target) {
    std::cout << name << " attacks " << target.getName() << " for " << attack << " damage!" << std::endl;
    target.takeDamage(attack);
}

// Méthode pour recevoir des dégâts
void Creature::takeDamage(int damage) {
    hp -= damage;
    if (hp < 0) hp = 0;
    std::cout << name << " has " << hp << " HP remaining" << std::endl;
}

// Vérifie si la créature est vivante
bool Creature::isAlive() const {
    return hp > 0;
}
