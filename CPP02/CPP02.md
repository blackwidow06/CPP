# CPP02 — Ad-hoc Polymorphism, Operator Overloading and Orthodox Canonical Class Form

## Introduction

Le CPP02 approfondit la programmation orientée objet en C++ et introduit des mécanismes permettant de rendre les classes plus flexibles et naturelles à utiliser.

Ce module aborde principalement :
- La forme canonique orthodoxe (OCF).
- La surcharge des opérateurs.
- Les fonctions et attributs statiques.
- Les références et les références constantes.
- La surcharge de fonctions.
- Les conversions de types.

---

## 1. Orthodox Canonical Form (OCF)

La forme canonique orthodoxe est une convention de conception des classes en C++98.

Elle repose sur quatre fonctions fondamentales :

1. **Constructeur par défaut** : initialise un nouvel objet.
2. **Constructeur de copie** : crée un objet à partir d'un autre.
3. **Opérateur d'affectation** : copie les données dans un objet déjà existant.
4. **Destructeur** : intervient lorsque l'objet est détruit.

Exemple :

```cpp
class Example
{
public:
    Example();
    Example(const Example &other);
    Example &operator=(const Example &other);
    ~Example();
};
```

### Constructeur de copie VS opérateur d'affectation

```cpp
Example a;
Example b(a); // Constructeur de copie

Example c;
c = a;        // Opérateur d'affectation
```

La différence est importante : le constructeur de copie crée un nouvel objet, tandis que l'opérateur d'affectation modifie un objet existant.

**À retenir :** l'OCF permet de maîtriser le comportement des objets lors de leur création, leur copie et leur destruction.

---

## 2. Surcharge des opérateurs (Operator Overloading)

La surcharge des opérateurs permet de redéfinir le comportement des opérateurs C++ pour les adapter à une classe.

Cela permet d'utiliser des objets comme des types natifs.

Exemple :

```cpp
Fixed a(10);
Fixed b(5);

Fixed c = a + b;
```

On peut notamment surcharger :

| Catégorie | Opérateurs |
|---|---|
| Comparaison | `>`, `<`, `>=`, `<=`, `==`, `!=` |
| Arithmétique | `+`, `-`, `*`, `/` |
| Incrémentation | `++`, `--` |
| Affichage | `<<` |

Exemple de déclaration :

```cpp
Fixed operator+(const Fixed &other) const;
bool operator==(const Fixed &other) const;
```

La surcharge permet de rendre les opérations plus intuitives et le code plus lisible.

### Surcharge de l'opérateur `<<`

L'opérateur `<<` permet d'afficher directement un objet avec `std::cout`.

```cpp
std::ostream &operator<<(std::ostream &out, const Fixed &fixed)
{
    out << fixed.toFloat();
    return out;
}
```

On peut ensuite écrire :

```cpp
std::cout << fixed << std::endl;
```

Cette fonction est généralement déclarée en dehors de la classe, car l'opérande de gauche est un flux `std::ostream`.

---

## 3. Pré-incrémentation et post-incrémentation

Il existe une différence importante entre les deux formes d'incrémentation.

```cpp
++a; // Pré-incrémentation
a++; // Post-incrémentation
```

### Pré-incrémentation

Modifie la valeur puis retourne l'objet modifié.

```cpp
Fixed &Fixed::operator++()
{
    ++_value;
    return *this;
}
```

### Post-incrémentation

Retourne une copie de l'ancienne valeur puis modifie l'objet.

```cpp
Fixed Fixed::operator++(int)
{
    Fixed temp(*this);
    ++_value;
    return temp;
}
```

Le paramètre `int` est fictif : il sert à différencier la signature de la pré-incrémentation.

Le même principe s'applique à `--`.

**À retenir :**
- Pré-incrémentation : retourne une référence.
- Post-incrémentation : retourne généralement une copie.

---

## 4. Membres statiques (static)

Le mot-clé `static` permet de déclarer un membre appartenant à la classe plutôt qu'à chaque objet individuellement.

### Attribut statique

```cpp
static const int VALUE = 8;
```

La valeur est commune à toutes les instances de la classe.

### Fonction membre statique

```cpp
static Fixed &min(Fixed &a, Fixed &b);
```

Une fonction statique peut être appelée directement avec le nom de la classe :

```cpp
Fixed::min(a, b);
```

Elle ne dépend pas d'un objet particulier et ne possède pas de pointeur `this`.

**À retenir :** `static` est utile lorsqu'une donnée ou une fonction concerne la classe dans son ensemble et non une instance particulière.

---

## 5. Surcharge de fonctions (Function Overloading)

La surcharge de fonctions permet de créer plusieurs fonctions portant le même nom, mais ayant des paramètres différents.

Exemple :

```cpp
void display(int value);
void display(float value);
void display(const std::string &value);
```

Le compilateur choisit automatiquement la fonction correspondant aux arguments transmis.

La surcharge peut se faire avec :
- Un nombre différent de paramètres.
- Des types de paramètres différents.
- Un ordre différent des types de paramètres.

Attention : changer uniquement le type de retour ne suffit pas pour surcharger une fonction.

Cette notion est également utilisée dans les constructeurs et les opérateurs.

---

## 6. Références et const

Le CPP02 approfondit l'utilisation des références et des références constantes.

### Référence modifiable

```cpp
Fixed &value;
```

Permet de modifier directement l'objet référencé.

### Référence constante

```cpp
const Fixed &value;
```

Permet d'accéder à l'objet sans pouvoir le modifier à travers cette référence.

### Pourquoi utiliser const ?

Exemple :

```cpp
void display(const Fixed &value);
```

Cette écriture permet :
- D'éviter une copie inutile.
- De garantir que l'objet ne sera pas modifié.
- De transmettre des objets volumineux efficacement.

### Retourner une référence

```cpp
Fixed &Fixed::getValue()
{
    return *this;
}
```

Retourner une référence permet de travailler directement avec l'objet original plutôt que de créer une copie.

Attention à ne jamais retourner une référence vers une variable locale qui sera détruite à la fin de la fonction.

---

## 7. Les conversions de types

Le CPP02 introduit également la conversion entre différents types numériques.

Dans le projet, on crée une classe `Fixed` capable de représenter des nombres à virgule fixe.

Le principe est de créer un type personnalisé qui possède sa propre représentation interne.

Les notions importantes à retenir :
- Conversion d'un type vers un autre.
- Constructeurs prenant différents types en paramètres.
- Fonctions de conversion comme `toInt()` et `toFloat()`.
- Importance de la précision et des pertes d'information lors des conversions.

---

## 8. Ce qu'il faut retenir du CPP02

À la fin de ce module, il faut maîtriser :

- Les quatre fonctions de l'OCF.
- La différence entre constructeur de copie et opérateur d'affectation.
- La surcharge des opérateurs.
- La différence entre pré-incrémentation et post-incrémentation.
- Le fonctionnement des membres statiques.
- La surcharge de fonctions.
- Les références et références constantes.
- Le retour par référence.
- Les conversions entre types.

---

## Conclusion

Le CPP02 permet de rendre les classes beaucoup plus puissantes en C++.

On apprend à contrôler le comportement des objets, à redéfinir les opérateurs et à mieux gérer les copies et les références.

Ces notions constituent une base importante pour la suite de la programmation orientée objet, notamment pour l'héritage, le polymorphisme et la gestion des objets.