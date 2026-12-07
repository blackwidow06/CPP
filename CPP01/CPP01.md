# CPP01 — Memory Allocation, Pointers to Members, References and Switch

## Introduction

Le module CPP01 approfondit les bases du C++ en introduisant plusieurs notions essentielles liées à la mémoire, aux pointeurs et à la manipulation des objets.

L'objectif est de comprendre comment les objets sont créés, stockés, manipulés et détruits, ainsi que de découvrir de nouvelles manières d'accéder aux données et aux fonctions d'une classe.

Ce module permet notamment de comprendre la différence entre la mémoire automatique et la mémoire dynamique, et d'apprendre à gérer soi-même le cycle de vie des objets.

---

## 1. Allocation mémoire : Stack et Heap

En C++, les variables et les objets peuvent être stockés dans différentes zones mémoire.

Les deux principales notions abordées dans ce module sont :

### Stack (pile)

La Stack est utilisée pour stocker les variables locales et les objets dont la durée de vie est automatiquement gérée.

Exemple :

```cpp
int number = 42;
Zombie zombie;
```

Caractéristiques :
- Allocation automatique.
- La mémoire est libérée automatiquement à la fin du bloc.
- Pas besoin d'utiliser `delete`.
- La durée de vie dépend de la portée de la variable.

### Heap (tas)

La Heap permet d'allouer dynamiquement de la mémoire pendant l'exécution du programme.

On utilise pour cela le mot-clé `new`.

```cpp
int *number = new int(42);
```

Caractéristiques :
- Allocation dynamique.
- La mémoire reste allouée jusqu'à sa libération.
- Le programmeur doit gérer sa destruction.
- On utilise `delete` pour libérer la mémoire.

Exemple :

```cpp
int *number = new int(42);

delete number;
```

**À retenir :**

| Stack | Heap |
|---|---|
| Allocation automatique | Allocation dynamique |
| Gestion automatique | Gestion manuelle |
| Durée de vie liée à la portée | Durée de vie contrôlée par le programmeur |
| Pas de `delete` | Utilisation de `delete` |

---

## 2. Allocation dynamique : new et delete

L'allocation dynamique permet de créer des variables et des objets dont la taille ou la durée de vie n'est pas nécessairement connue à l'avance.

### new

Le mot-clé `new` permet de réserver de la mémoire et de construire un objet.

```cpp
int *number = new int;
*number = 42;
```

On peut également initialiser directement la valeur :

```cpp
int *number = new int(42);
```

Avec une classe :

```cpp
Zombie *zombie = new Zombie("Bob");
```

### delete

Le mot-clé `delete` permet de libérer la mémoire précédemment allouée avec `new`.

```cpp
delete zombie;
```

Pour un tableau créé avec `new[]`, il faut utiliser `delete[]`.

```cpp
int *numbers = new int[10];

delete[] numbers;
```

**Attention :**

- `new` doit être associé à `delete`.
- `new[]` doit être associé à `delete[]`.
- Oublier de libérer la mémoire peut provoquer une fuite mémoire (*memory leak*).
- Après un `delete`, le pointeur ne doit plus être utilisé.

---

## 3. Pointeurs

Un pointeur est une variable qui contient l'adresse mémoire d'une autre variable ou d'un objet.

Déclaration :

```cpp
int number = 42;
int *ptr = &number;
```

Ici :
- `number` contient la valeur 42.
- `&number` représente l'adresse de `number`.
- `ptr` contient cette adresse.
- `*ptr` permet d'accéder à la valeur située à cette adresse.

Exemple :

```cpp
std::cout << number << std::endl;
std::cout << ptr << std::endl;
std::cout << *ptr << std::endl;
```

### Les opérateurs importants

| Opérateur | Signification |
|---|---|
| `&` | Récupère l'adresse d'une variable |
| `*` | Déclare un pointeur ou déréférence un pointeur |
| `->` | Accède à un membre d'un objet via un pointeur |

Exemple avec un objet :

```cpp
Zombie *zombie = new Zombie("Bob");

zombie->announce();

delete zombie;
```

L'opérateur `->` est une manière simplifiée d'écrire :

```cpp
(*zombie).announce();
```

---

## 4. Références

Une référence est un autre nom donné à une variable existante.

Contrairement à un pointeur, une référence doit être initialisée dès sa déclaration et ne peut pas être réassignée pour désigner une autre variable.

Exemple :

```cpp
int number = 42;
int &reference = number;

reference = 100;
```

La variable `number` contient maintenant 100.

### Différences entre pointeur et référence

| Pointeur | Référence |
|---|---|
| Peut être nul (`NULL`) | Doit référencer un objet valide |
| Peut changer d'adresse | Ne peut pas être redirigée |
| Utilise `*` pour accéder à la valeur | S'utilise comme une variable |
| Peut être non initialisé | Doit être initialisée |

### Quand utiliser une référence ?

Les références sont particulièrement utiles pour :
- Éviter de copier inutilement des objets.
- Modifier directement une variable.
- Passer des objets à une fonction.
- Garantir qu'un paramètre désigne un objet valide.

Exemple :

```cpp
void changeValue(int &number)
{
    number = 100;
}
```

On peut également utiliser une référence constante :

```cpp
void display(const std::string &text)
{
    std::cout << text << std::endl;
}
```

`const` empêche la fonction de modifier l'objet référencé.

---

## 5. Pointeurs vers membres

Le C++ permet de créer des pointeurs qui désignent directement un attribut ou une méthode d'une classe.

Il ne s'agit pas de simples pointeurs vers une adresse mémoire classique : ils représentent un membre appartenant à une classe.

### Pointeur vers un attribut

Exemple :

```cpp
class Example
{
public:
    int value;
};
```

On peut déclarer un pointeur vers l'attribut `value` :

```cpp
int Example::*ptr = &Example::value;
```

Pour l'utiliser :

```cpp
Example object;
object.*ptr = 42;
```

L'opérateur `.*` permet d'accéder au membre à travers un objet.

Avec un pointeur vers un objet, on utilise `->*`.

```cpp
Example *object = new Example;

object->*ptr = 42;

delete object;
```

### Pointeur vers une méthode

Il est également possible de créer un pointeur vers une fonction membre.

```cpp
class Example
{
public:
    void sayHello()
    {
        std::cout << "Hello!" << std::endl;
    }
};
```

Déclaration :

```cpp
void (Example::*funcPtr)() = &Example::sayHello;
```

Utilisation :

```cpp
Example object;

(object.*funcPtr)();
```

**À retenir :**

- `.*` : accéder à un membre depuis un objet.
- `->*` : accéder à un membre depuis un pointeur vers un objet.
- `&Class::member` : récupérer un pointeur vers un membre.

---

## 6. Switch

L'instruction `switch` permet d'exécuter différentes portions de code selon la valeur d'une expression.

Elle constitue une alternative au regroupement de plusieurs conditions `if / else if`.

Exemple :

```cpp
int choice = 2;

switch (choice)
{
    case 1:
        std::cout << "Option 1" << std::endl;
        break;

    case 2:
        std::cout << "Option 2" << std::endl;
        break;

    case 3:
        std::cout << "Option 3" << std::endl;
        break;

    default:
        std::cout << "Invalid option" << std::endl;
        break;
}
```

### Les éléments importants

- `switch` : démarre la structure conditionnelle.
- `case` : définit une valeur possible.
- `break` : arrête l'exécution du switch.
- `default` : définit le comportement par défaut.

### Attention au break

Sans `break`, le programme continue d'exécuter les instructions des cases suivants.

Ce comportement s'appelle le *fallthrough*.

Le `switch` est particulièrement utile lorsque l'on doit comparer une même variable à plusieurs valeurs constantes.

---

## 7. Les constructeurs et destructeurs

Le CPP01 permet également de mieux comprendre le cycle de vie des objets.

### Constructeur

Le constructeur est appelé automatiquement lorsqu'un objet est créé.

Il permet notamment d'initialiser ses attributs.

```cpp
class Example
{
public:
    Example()
    {
        std::cout << "Constructor called" << std::endl;
    }
};
```

### Destructeur

Le destructeur est appelé automatiquement lorsqu'un objet est détruit.

Il permet notamment de libérer les ressources utilisées par l'objet.

```cpp
class Example
{
public:
    ~Example()
    {
        std::cout << "Destructor called" << std::endl;
    }
};
```

Dans le cas d'une allocation dynamique, le destructeur est appelé lors de l'utilisation de `delete`.

---

## 8. Les bonnes pratiques

Quelques règles importantes à retenir :

- Toujours libérer la mémoire allouée dynamiquement.
- Ne jamais utiliser un pointeur après avoir libéré sa mémoire.
- Utiliser `delete[]` avec les tableaux créés avec `new[]`.
- Préférer les références lorsqu'un objet doit être transmis sans être copié et qu'il doit obligatoirement exister.
- Utiliser `const` lorsque les données ne doivent pas être modifiées.
- Initialiser les pointeurs correctement.
- Comprendre le cycle de vie des objets pour éviter les fuites mémoire.

---

## 9. Ce qu'il faut retenir du CPP01

À la fin de ce module, il faut être capable de :

- Comprendre la différence entre Stack et Heap.
- Allouer et libérer de la mémoire avec `new` et `delete`.
- Manipuler des pointeurs.
- Comprendre le fonctionnement des références.
- Faire la différence entre pointeurs et références.
- Utiliser les pointeurs vers membres.
- Comprendre et utiliser les instructions `switch`.
- Comprendre le rôle des constructeurs et destructeurs.
- Éviter les fuites mémoire.

### Conclusion

Le CPP01 marque une étape importante dans l'apprentissage du C++.

On commence à comprendre plus précisément comment les objets sont stockés en mémoire, comment ils sont manipulés et comment gérer leur durée de vie.

Ces notions seront essentielles pour les prochains modules, notamment pour comprendre la gestion des ressources, les copies d'objets, les références et le polymorphisme.