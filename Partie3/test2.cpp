#include <iostream>
#include "Creature.h"

using namespace std;

void bar(Creature c1) {
    Creature c2("Troll", 120, 30);
    cout << "Nombre de créatures: " << Creature::getCount() << endl;
}

void test2() {
    cout << "Test 2: \n";
    Creature c1("Skeleton", 60, 12);
    bar(c1);
    cout << "Nombre de créatures: " << Creature::getCount() << endl;
}

int main() {
    test2();
    return 0;
}
