# Partie 3: CESI & Dragons - Compteur de créatures

## Objectif
Implémenter un compteur commun à toutes les créatures qui:
- S'incrémente lors de la création d'une créature (constructeur)
- Se décrémente lors de la destruction d'une créature (destructeur)

## Modifications réalisées

### 1. Diagramme de classes (modifications)

```mermaid
classDiagram
    class Creature {
        -string name
        -int hp
        -int attack
        -static int count
        +Creature(string name, int hp, int attack)
        +Creature(const Creature& other)
        +~Creature()
        +getName() string
        +getHp() int
        +getAttack() int
        +static getCount() int
        +attackTarget(Creature& target) void
        +takeDamage(int damage) void
        +isAlive() bool
    }

    class Heros {
        -string name
        -int hp
        -int attack
        +Heros(string name, int hp, int attack)
        +~Heros()
        +getName() string
        +getHp() int
        +getAttack() int
        +attackTarget(Creature& target) void
        +takeDamage(int damage) void
        +isAlive() bool
    }

    Heros ..> Creature : uses
```

**Classe Creature:**
- Ajout d'un attribut **static** `count : int`
- Ajout d'une méthode **static** `getCount() : int`
- Le constructeur incrémente `count`
- Le constructeur par copie incrémente `count`
- Le destructeur décrémente `count`

### 2. Implémentation

**Variable statique:**
```cpp
static int count; // Déclaration dans Creature.h
int Creature::count = 0; // Initialisation dans Creature.cpp
```

**Constructeur:**
```cpp
Creature::Creature(...) {
    count++; // Incrémente le compteur
}
```

**Destructeur:**
```cpp
Creature::~Creature() {
    count--; // Décrémente le compteur
}
```

## Tests

### Test 1 - Portée et durée de vie
Créatures locales dans une fonction `foo()`.

**Affichage attendu:**
- Création de c2 et c3 → count = 2
- Appel de foo() → création de c1 → count = 3
- Sortie de foo() → destruction de c1 → count = 2
- Fin de test1() → destruction de c2 et c3 → count = 0

### Test 2 - Passage par valeur
Passage d'une créature par valeur (appelle le constructeur par copie).

**Affichage attendu:**
- Création de c1 → count = 1
- Appel de bar(c1) → copie de c1 → count = 2
- Création de c2 → count = 3
- Sortie de bar() → destruction de c2 et copie de c1 → count = 1
- Fin de test2() → destruction de c1 → count = 0

## Compilation et exécution

```bash
cd Partie3
make
./main   # Programme principal avec combat
./test1  # Test 1
./test2  # Test 2
```

## Note importante
Le constructeur par copie doit aussi incrémenter le compteur car il crée une nouvelle instance de l'objet!
