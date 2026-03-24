#include <iostream>
#include "Creature.h"

using namespace std;

void foo() {
    Creature c1("Dragon", 100, 25);
    cout << "Nombre de créatures: " << Creature::getCount() << endl;
}

void test1() {
    cout << "Test 1: \n";
    Creature c2("Goblin", 50, 10);
    Creature c3("Orc", 80, 15);
    cout << "Nombre de créatures: " << Creature::getCount() << endl;
    foo();
    cout << "Nombre de créatures: " << Creature::getCount() << endl;
}

int main() {
    test1();
    return 0;
}
