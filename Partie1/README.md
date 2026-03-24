# Partie 1: Les bugs du stagiaire

## Problème identifié

Le bug se trouve dans la méthode `execute()` de la classe `Transaction`:

```cpp
bool execute() {
    from->balance -= amount;  // ⚠️ Débite TOUJOURS le compte
    if (from->balance > 0) {
        to->balance += amount;
        return true;
    }
    return false;  // Transaction échoue mais l'argent a déjà été débité!
}
```

**Le problème:** L'argent est débité du compte émetteur **avant** de vérifier si le solde est suffisant. Si la transaction échoue, l'argent a déjà été retiré, créant un découvert.

## Solution: Encapsulation

### Principe de l'encapsulation
L'encapsulation consiste à:
1. Rendre les attributs **privés** (`private`)
2. Exposer uniquement des **méthodes publiques** pour interagir avec l'objet
3. Contrôler l'accès et les modifications aux données

### Avantages
- Empêche la modification directe des attributs (`balance`)
- Force l'utilisation de méthodes contrôlées (`deposit`, `withdraw`)
- Permet de valider les opérations avant de les exécuter
- Protège l'intégrité des données

## Fichiers

### 1. `bank.cpp`
Code original avec le bug (balance publique).

### 2. `bank_corrected.cpp`
Code corrigé avec encapsulation:
- `balance` devient **private**
- Ajout de méthodes:
  - `getBalance()`: retourne le solde
  - `deposit(amount)`: dépose de l'argent
  - `withdraw(amount)`: retire de l'argent (vérifie d'abord le solde!)

### 3. `bank_with_const.cpp`
Amélioration avec le mot-clé `const`:
- Paramètres passés par valeur: `const double amount`
- Paramètres passés par pointeur: `BankAccount* const from`
- Méthodes qui ne modifient pas l'objet: `double getBalance() const`

## Compilation et exécution

```bash
cd Partie1
g++ -o bank bank.cpp
./bank

g++ -o bank_corrected bank_corrected.cpp
./bank_corrected

g++ -o bank_with_const bank_with_const.cpp
./bank_with_const
```

## Résultat attendu

**Avec le bug (bank.cpp):**
```
Transaction successful
500
1000
Transaction failed
-4000  ← Découvert créé!
500
```

**Après correction (bank_corrected.cpp):**
```
Transaction successful
500
1000
Transaction failed
1000   ← Le solde est préservé!
500
```
