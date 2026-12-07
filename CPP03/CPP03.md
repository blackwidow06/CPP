# CPP03 — Inheritance

## Introduction

Le CPP03 introduit l'héritage en programmation orientée objet.

L'héritage permet de créer une nouvelle classe à partir d'une classe existante. La nouvelle classe récupère les attributs et les méthodes accessibles de sa classe mère et peut ajouter ses propres fonctionnalités ou modifier certains comportements.

Ce mécanisme permet notamment :
- D'éviter de répéter du code.
- De réutiliser des fonctionnalités existantes.
- De spécialiser une classe.
- D'organiser les classes sous forme de hiérarchie.

---

## 1. L'héritage (Inheritance)

L'héritage permet à une classe de récupérer les caractéristiques d'une autre classe.

On distingue deux notions :

- **Classe mère (Base class)** : classe dont on hérite.
- **Classe fille (Derived class)** : classe qui hérite d'une autre classe.

Exemple :

```cpp
class Animal
{
public:
    void eat();
};

class Dog : public Animal
{
public:
    void bark();
};
```

Ici, `Dog` hérite de `Animal`.

Un objet `Dog` peut donc utiliser :
- La méthode `eat()` héritée de `Animal`.
- Sa propre méthode `bark()`.

### Syntaxe

```cpp
class Derived : public Base
{
};
```

Le mot-clé `public` définit le type d'héritage.

### Les trois types d'héritage

| Type | Fonctionnement |
|---|---|
| `public` | Conserve les niveaux d'accès public et protected |
| `protected` | Les membres publics et protected deviennent protected |
| `private` | Les membres publics et protected deviennent private |

En pratique, l'héritage public est le plus courant lorsqu'une classe fille représente une spécialisation de sa classe mère.

---

## 2. Les niveaux de visibilité : private, protected et public

L'héritage introduit une notion importante : `protected`.

Il existe trois niveaux de visibilité en C++ :

| Niveau | Accessible dans la classe | Dans une classe fille | Depuis l'extérieur |
|---|---|---|---|
| `private` | Oui | Non, directement | Non |
| `protected` | Oui | Oui | Non |
| `public` | Oui | Oui | Oui |

### private

Un attribut `private` ne peut être utilisé directement que dans sa classe d'origine.

Même une classe fille ne peut pas y accéder directement.

### protected

Un attribut `protected` est accessible :
- Dans la classe qui le déclare.
- Dans ses classes filles.

Mais il reste inaccessible depuis l'extérieur.

Exemple :

```cpp
class Animal
{
protected:
    int age;
};

class Dog : public Animal
{
public:
    void setAge(int value)
    {
        age = value;
    }
};
```

La classe `Dog` peut accéder à `age` grâce à `protected`.

**À retenir :** `protected` est particulièrement utile lorsqu'on souhaite partager des attributs ou des méthodes avec les classes filles sans les rendre accessibles publiquement.

---

## 3. Le chaînage des constructeurs et destructeurs

Lorsqu'une classe hérite d'une autre, la construction et la destruction des objets suivent un ordre précis.

### Construction

La classe mère est toujours construite avant la classe fille.

Exemple :

```cpp
class Animal
{
public:
    Animal()
    {
        std::cout << "Animal constructor" << std::endl;
    }
};

class Dog : public Animal
{
public:
    Dog()
    {
        std::cout << "Dog constructor" << std::endl;
    }
};
```

Lorsqu'on crée un `Dog`, l'ordre est :

1. Constructeur de `Animal`.
2. Constructeur de `Dog`.

### Destruction

La destruction se fait dans l'ordre inverse :

1. Destructeur de `Dog`.
2. Destructeur de `Animal`.

Pourquoi ?

Parce que la classe fille dépend de la classe mère. Il faut donc construire la classe mère avant la fille et détruire la fille avant la mère.

**À retenir :** construction de haut en bas dans la hiérarchie, destruction de bas en haut.

---

## 4. Initialisation de la classe mère

Lorsqu'une classe fille possède un constructeur, elle peut appeler explicitement le constructeur de sa classe mère grâce à la liste d'initialisation.

Exemple :

```cpp
class Dog : public Animal
{
public:
    Dog(const std::string &name) : Animal(name)
    {
    }
};
```

La partie :

```cpp
: Animal(name)
```

permet d'appeler le constructeur de la classe mère avec le paramètre `name`.

C'est particulièrement important lorsque la classe mère ne possède pas de constructeur par défaut ou lorsqu'elle doit recevoir des paramètres spécifiques.

---

## 5. Redéfinition de méthodes (Method Overriding)

Une classe fille peut redéfinir une méthode héritée afin de lui donner un comportement différent.

Exemple :

```cpp
class Animal
{
public:
    void makeSound()
    {
        std::cout << "Some sound" << std::endl;
    }
};

class Dog : public Animal
{
public:
    void makeSound()
    {
        std::cout << "Woof!" << std::endl;
    }
};
```

La classe `Dog` possède maintenant sa propre version de `makeSound()`.

Cette méthode masque la méthode héritée lorsqu'on appelle `makeSound()` sur un objet `Dog`.

Dans le CPP03, on découvre également que la classe fille peut redéfinir une méthode pour adapter son comportement sans réécrire toute la classe mère.

Cette notion sera approfondie avec le polymorphisme dans les prochains modules.

---

## 6. Réutilisation du code

L'un des principaux avantages de l'héritage est de pouvoir réutiliser du code existant.

Imaginons une classe `ClapTrap` qui possède :
- Des points de vie.
- Des points d'énergie.
- Des dégâts d'attaque.
- Des méthodes pour attaquer, se réparer et recevoir des dégâts.

On peut créer plusieurs classes filles qui récupèrent ces fonctionnalités :

```cpp
class ScavTrap : public ClapTrap
{
};

class FragTrap : public ClapTrap
{
};
```

Chaque classe fille peut ensuite :
- Modifier certaines caractéristiques.
- Redéfinir certaines méthodes.
- Ajouter ses propres méthodes.

Cela évite de réécrire les fonctionnalités communes dans chaque classe.

---

## 7. Le mot-clé virtual

Le mot-clé `virtual` permet de préparer une méthode à être redéfinie avec un comportement polymorphique.

Exemple :

```cpp
class Animal
{
public:
    virtual void makeSound()
    {
        std::cout << "Animal sound" << std::endl;
    }

    virtual ~Animal()
    {
    }
};
```

Lorsqu'une méthode est virtuelle, le programme peut sélectionner la version correspondant au type réel de l'objet, même lorsqu'on manipule celui-ci à travers un pointeur vers la classe mère.

Le destructeur virtuel est également important lorsqu'on prévoit de détruire des objets dérivés à travers un pointeur vers la classe mère.

**À retenir :** le CPP03 introduit la notion de `virtual`, qui sera essentielle pour comprendre le polymorphisme du CPP04.

---

## 8. Ce qu'il faut retenir du CPP03

À la fin de ce module, il faut maîtriser :

- Le principe de l'héritage.
- La différence entre classe mère et classe fille.
- La syntaxe `class Derived : public Base`.
- Les différences entre `private`, `protected` et `public`.
- Le rôle du mot-clé `protected`.
- Le chaînage des constructeurs et destructeurs.
- L'appel au constructeur parent avec une liste d'initialisation.
- La redéfinition de méthodes.
- La réutilisation du code grâce à l'héritage.
- Le rôle du mot-clé `virtual`.

---

## Conclusion

Le CPP03 introduit l'héritage, un des piliers de la programmation orientée objet.

On apprend à construire des classes à partir d'autres classes, à partager des fonctionnalités et à spécialiser des comportements.

Cette notion permet de créer des architectures plus organisées, évite les répétitions de code et prépare à comprendre le polymorphisme, qui sera approfondi dans le CPP04.