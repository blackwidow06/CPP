# CPP04 — Subtype Polymorphism, Abstract Classes and Interfaces

## Introduction

Le CPP04 approfondit la programmation orientée objet en C++.

On apprend notamment à utiliser le polymorphisme, les fonctions virtuelles et les classes abstraites. On découvre également comment gérer correctement la mémoire lorsqu'une classe possède des objets dynamiques.

## 1. Le polymorphisme

Le polymorphisme permet d'utiliser un pointeur ou une référence vers une classe mère pour manipuler différents objets de classes filles.

Exemple :

```cpp
Animal* animal = new Dog();
Animal* animal2 = new Cat();

animal->makeSound();
animal2->makeSound();
```

Même si les deux pointeurs sont de type `Animal*`, chaque objet peut produire son propre comportement.

C'est ce qu'on appelle le **polymorphisme** : une même fonction peut avoir des comportements différents selon le type réel de l'objet.

## 2. Les fonctions virtuelles (`virtual`)

Pour que le polymorphisme fonctionne correctement, la fonction de la classe mère doit être déclarée avec `virtual`.

```cpp
class Animal
{
public:
    virtual void makeSound() const;
};
```

Les classes filles peuvent ensuite redéfinir cette fonction :

```cpp
class Dog : public Animal
{
public:
    void makeSound() const;
};
```

Sans `virtual`, l'appel d'une fonction à travers un pointeur vers la classe mère utilise la version de la classe mère.

Avec `virtual`, C++ appelle la version correspondant au type réel de l'objet.

**À retenir :** `virtual` permet de choisir le comportement à l'exécution plutôt qu'à partir du type du pointeur.

## 3. Le destructeur virtuel

Lorsqu'on manipule des objets avec des pointeurs vers une classe mère, il faut faire attention à leur destruction.

```cpp
class Animal
{
public:
    virtual ~Animal();
};
```

Pourquoi ?

```cpp
Animal* animal = new Dog();

delete animal;
```

Si le destructeur de `Animal` n'est pas virtuel, la destruction de l'objet dérivé peut ne pas se faire correctement.

Avec un destructeur virtuel, les destructeurs sont appelés dans le bon ordre :
- Le destructeur de la classe fille.
- Puis le destructeur de la classe mère.

**À retenir :** une classe destinée à être utilisée comme classe mère polymorphique doit généralement posséder un destructeur virtuel.

## 4. Les classes abstraites

Une classe abstraite est une classe qui ne peut pas être instanciée directement.

Pour créer une classe abstraite, on déclare au moins une fonction virtuelle pure :

```cpp
class Animal
{
public:
    virtual void makeSound() const = 0;
};
```

Le `= 0` signifie que la fonction est virtuelle pure.

On ne peut donc pas faire :

```cpp
Animal animal; // Impossible
```

En revanche, une classe fille peut implémenter cette fonction :

```cpp
class Dog : public Animal
{
public:
    void makeSound() const;
};
```

Une classe fille qui n'implémente pas toutes les fonctions virtuelles pures reste elle aussi abstraite.

On utilise les classes abstraites lorsqu'une classe sert de modèle commun, mais qu'elle ne doit pas être utilisée directement.

## 5. La classe `Brain` et la mémoire dynamique

Lorsqu'une classe possède un pointeur vers un objet créé avec `new`, elle doit gérer sa mémoire.

Exemple :

```cpp
class Dog
{
private:
    Brain* brain;

public:
    Dog();
    ~Dog();
};
```

Dans le constructeur :

```cpp
Dog::Dog()
{
    brain = new Brain();
}
```

Dans le destructeur :

```cpp
Dog::~Dog()
{
    delete brain;
}
```

Chaque objet `Dog` possède ainsi son propre objet `Brain`.

Il faut penser à libérer toute mémoire allouée dynamiquement pour éviter les fuites mémoire.

## 6. Les copies profondes (Deep Copy)

Lorsqu'une classe contient un pointeur, une copie classique peut créer un problème.

Une copie superficielle (*Shallow Copy*) copie uniquement l'adresse du pointeur.

Les deux objets pointent alors vers le même espace mémoire.

Cela peut provoquer :
- Des modifications partagées entre les deux objets.
- Une double libération de mémoire.
- Des erreurs de mémoire.

Une copie profonde (*Deep Copy*) crée une nouvelle allocation et copie le contenu de l'objet original.

Exemple :

```cpp
Dog::Dog(const Dog& other)
{
    brain = new Brain(*other.brain);
}
```

Il faut également gérer l'opérateur d'affectation `operator=` pour éviter les copies superficielles.

**À retenir :** dès qu'une classe gère elle-même une ressource dynamique, il faut réfléchir à son constructeur de copie, son opérateur d'affectation et son destructeur.

## Ce qu'il faut retenir

| Notion | Utilité |
|---|---|
| `virtual` | Permet le polymorphisme |
| `override` | Indique qu'une fonction redéfinit une fonction virtuelle héritée |
| Destructeur virtuel | Assure la bonne destruction des objets dérivés |
| `= 0` | Déclare une fonction virtuelle pure |
| Classe abstraite | Empêche l'instanciation directe d'une classe |
| `new` / `delete` | Alloue et libère la mémoire dynamique |
| Deep Copy | Copie réellement les données au lieu de partager les pointeurs |

## Conclusion

Le CPP04 apprend à aller plus loin que le simple héritage.

On découvre comment plusieurs classes peuvent partager une interface tout en ayant des comportements différents, comment empêcher l'instanciation de classes trop générales et comment gérer correctement les ressources dynamiques.

Ces notions sont fondamentales pour comprendre les architectures orientées objet en C++.