#include "Heros.h"
#include <iostream>

// Constructeur
Heros::Heros(std::string name, int hp, int attack) : name(name), hp(hp), attack(attack) {
    std::cout << "A hero has been created (" << name << ")" << std::endl;
}

// Destructeur
Heros::~Heros() {
    std::cout << "A hero has been destroyed (" << name << ")" << std::endl;
}

// Getters
std::string Heros::getName() const {
    return name;
}

int Heros::getHp() const {
    return hp;
}

int Heros::getAttack() const {
    return attack;
}

// Méthode pour attaquer
void Heros::attackTarget(Creature& target) {
    std::cout << name << " attacks " << target.getName() << " for " << attack << " damage!" << std::endl;
    target.takeDamage(attack);
}

// Méthode pour recevoir des dégâts
void Heros::takeDamage(int damage) {
    hp -= damage;
    if (hp < 0) hp = 0;
    std::cout << name << " has " << hp << " HP remaining" << std::endl;
}

// Vérifie si le héros est vivant
bool Heros::isAlive() const {
    return hp > 0;
}
