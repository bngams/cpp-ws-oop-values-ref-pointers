# Partie 2: Constructeurs et Destructeurs

## Questions

### 1. Comment fonctionne le passage par valeur ?
Le passage par valeur crée une **copie** de l'objet passé en paramètre. Le constructeur par copie est appelé.

**Avantages:**
- La fonction ne peut pas modifier l'objet original
- Sécurité: pas d'effets de bord

**Inconvénients:**
- Coût en mémoire et en performance (copie complète de l'objet)
- Inefficace pour les gros objets

### 2. Comment fonctionne le passage par référence ?
Le passage par référence passe une **référence** à l'objet original. Aucune copie n'est créée.

**Avantages:**
- Performance: pas de copie
- Efficace pour les gros objets
- Permet de modifier l'objet original si nécessaire

**Inconvénients:**
- Risque de modification non intentionnelle de l'objet original
- Solution: utiliser `const` pour éviter les modifications

## Codes de test

Les 4 codes dans `creature.cpp` illustrent les différents modes de passage de paramètres:

### Code 1: Passage par valeur
```cpp
void foo(Creature c) {
    cout << "foo" << endl;
}

int main(int argc, char const *argv[])
{
    Creature qgrx;
    Creature shrck = qgrx;
    cout << "before foo" << endl;
    foo(qgrx);
    cout << "after foo" << endl;
    return 0;
}
```

**Affichage produit:**
```
A creature has been duplicated
before foo
A creature has been duplicated
foo
A Creature has been destroyed
after foo
A Creature has been destroyed
A Creature has been destroyed
```

**Explication analytique:**
1. `Creature qgrx;` - Crée un objet (pas de message car constructeur par défaut)
2. `Creature shrck = qgrx;` - Appelle le constructeur par copie → "A creature has been duplicated"
3. `cout << "before foo"` → "before foo"
4. `foo(qgrx)` - Passage par valeur, appelle le constructeur par copie → "A creature has been duplicated"
5. Dans `foo()` → "foo"
6. Fin de `foo()`, destruction du paramètre copié → "A Creature has been destroyed"
7. `cout << "after foo"` → "after foo"
8. Fin du `main()`, destruction de `shrck` → "A Creature has been destroyed"
9. Destruction de `qgrx` → "A Creature has been destroyed"

### Code 2: Passage par référence
```cpp
void foo2(Creature &c) {
    cout << "foo" << endl;
}

int main(int argc, char const *argv[])
{
    Creature qgrx2;
    cout << "before foo" << endl;
    foo2(qgrx2);
    cout << "after foo" << endl;
    return 0;
}
```

**Affichage produit:**
```
before foo
foo
after foo
A Creature has been destroyed
```

**Explication analytique:**
1. `Creature qgrx2;` - Crée un objet (pas de message)
2. `cout << "before foo"` → "before foo"
3. `foo2(qgrx2)` - Passage par référence, **AUCUNE copie** créée
4. Dans `foo2()` → "foo"
5. Fin de `foo2()`, aucune destruction (c'est juste une référence)
6. `cout << "after foo"` → "after foo"
7. Fin du `main()`, destruction de `qgrx2` → "A Creature has been destroyed"

**Différence clé avec Code 1:** Aucun appel au constructeur par copie, pas de destruction intermédiaire.

### Code 3: Passage par pointeur avec création dynamique
```cpp
void bar(Creature* c) {
    cout << "bar" << endl;
    delete c;
}

int main(int argc, char const *argv[])
{
    Creature qgrx;
    Creature *shrck = new Creature(qgrx);
    cout << "before bar" << endl;
    bar(shrck);
    cout << "after bar" << endl;
    return 0;
}
```

**Affichage produit:**
```
A creature has been duplicated
before bar
bar
A Creature has been destroyed
after bar
A Creature has been destroyed
```

**Explication analytique:**
1. `Creature qgrx;` - Crée un objet sur la pile (pas de message)
2. `new Creature(qgrx)` - Crée un objet dynamique en copiant `qgrx` → "A creature has been duplicated"
3. `cout << "before bar"` → "before bar"
4. `bar(shrck)` - Passage du pointeur (pas de copie, juste l'adresse)
5. Dans `bar()` → "bar"
6. `delete c;` - Destruction de l'objet pointé → "A Creature has been destroyed"
7. `cout << "after bar"` → "after bar"
8. Fin du `main()`, destruction de `qgrx` → "A Creature has been destroyed"

**Points importants:**
- Le pointeur lui-même est passé par valeur, mais aucune copie de l'objet Creature n'est faite lors du passage
- L'objet créé avec `new` est sur le tas (heap) et doit être supprimé avec `delete`
- La fonction `bar()` prend la responsabilité de détruire l'objet

### Code 4: Retour par valeur avec passage par référence
```cpp
Creature foo(Creature &c) {
    cout << "foo" << endl;
    Creature local = c;
    return local;
}

int main(int argc, char const *argv[])
{
    Creature qgrx;
    cout << "before foo" << endl;
    Creature shrck = foo(qgrx);
    cout << "after foo" << endl;
    return 0;
}
```

**Affichage produit:**
```
before foo
foo
A creature has been duplicated
after foo
A Creature has been destroyed
A Creature has been destroyed
```

**Explication analytique:**
1. `Creature qgrx;` - Crée un objet (pas de message)
2. `cout << "before foo"` → "before foo"
3. `foo(qgrx)` - Passage par référence (pas de copie)
4. Dans `foo()` → "foo"
5. `Creature local = c;` - Copie de `c` dans `local` → "A creature has been duplicated"
6. `return local;` - Retour par valeur, mais optimisation RVO (Return Value Optimization) évite une copie supplémentaire
7. Fin de `foo()`, destruction de `local` (déjà copié dans shrck grâce à RVO)
8. `cout << "after foo"` → "after foo"
9. Fin du `main()`, destruction de `shrck` → "A Creature has been destroyed"
10. Destruction de `qgrx` → "A Creature has been destroyed"

**Points importants:**
- Le passage par référence évite une première copie
- Le retour par valeur crée normalement une copie, mais le compilateur optimise souvent avec RVO
- Sans RVO, on verrait "A creature has been duplicated" deux fois (une pour `local = c`, une pour le retour)

Décommentez chaque section pour tester les différents comportements.
