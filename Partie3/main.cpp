#include <iostream>
#include "Creature.h"
#include "Heros.h"

using namespace std;

int main() {
    cout << "=== CESI & Dragons Game ===" << endl;
    cout << "Initial creature count: " << Creature::getCount() << endl << endl;

    // Créer un héros
    Heros hero("Aragorn", 150, 30);

    // Créer des créatures
    Creature dragon("Smaug", 200, 40);
    Creature goblin("Gollum", 50, 15);
    Creature orc("Azog", 100, 25);

    cout << "\nNombre de créatures: " << Creature::getCount() << endl << endl;

    // Combat
    while (dragon.isAlive() && hero.isAlive()) {
        hero.attackTarget(dragon);
        if (dragon.isAlive()) {
            dragon.attackTarget(hero);
        }
    }

    cout << "\n=== Fin du combat ===" << endl;
    cout << "Nombre de créatures restantes: " << Creature::getCount() << endl;

    return 0;
}
