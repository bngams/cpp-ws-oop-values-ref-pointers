#include <iostream>
using namespace std;

class Creature {
private:
    int a;
public:
    Creature() {} // Constructeur par défaut sans paramètre
    Creature(const Creature &c) { // Constructeur par copie
        cout << "A creature has been duplicated" << endl;
    }
    ~Creature() {
        // Destructeur
        cout << "A Creature has been destroyed" << endl;
    }
};

// Example of different parameter passing modes

// Code 1: Pass by value
void foo(Creature c) {
    cout << "foo" << endl;
}

// Code 2: Pass by reference
void foo2(Creature &c) {
    cout << "foo" << endl;
}

// Code 3: Pass by value with const
void bar(Creature* c) {
    cout << "bar" << endl;
}

// Code 4: Pass by reference with const
void baz(Creature &c) {
    cout << "foo" << endl;
}

int main(int argc, char const *argv[])
{
    cout << "=== Test Code 1: Pass by value ===" << endl;
    Creature qgrx;
    Creature shrck = qgrx;
    cout << "before foo" << endl;
    foo(qgrx);
    cout << "after foo" << endl;
    return 0;

    // Uncomment to test other codes:

    // cout << "=== Test Code 2: Pass by reference ===" << endl;
    // Creature qgrx2;
    // cout << "before foo" << endl;
    // foo2(qgrx2);
    // cout << "after foo" << endl;
    // return 0;

    // cout << "=== Test Code 3: Pass by pointer ===" << endl;
    // Creature qgrx3;
    // Creature *shrck3 = new Creature(qgrx3);
    // cout << "before bar" << endl;
    // bar(shrck3);
    // cout << "after bar" << endl;
    // return 0;

    // cout << "=== Test Code 4: Pass by reference (no copy) ===" << endl;
    // Creature local = c;
    // Creature qgrx4;
    // cout << "before foo" << endl;
    // Creature shrck4 = foo(qgrx4);
    // cout << "after foo" << endl;
    // return 0;
}
