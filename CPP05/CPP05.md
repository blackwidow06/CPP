# CPP05 — Repetition and Exceptions

## Introduction

Le CPP05 approfondit la programmation orientée objet en C++.

On apprend à gérer les erreurs avec les exceptions, à faire communiquer plusieurs classes entre elles et à utiliser des classes abstraites pour créer des structures plus évolutives.

## 1. Les exceptions (`try`, `catch`, `throw`)

Les exceptions permettent de gérer les erreurs sans interrompre brutalement le programme.

Trois mots-clés sont essentiels :

- `try` : contient le code susceptible de provoquer une erreur.
- `throw` : déclenche une exception.
- `catch` : récupère et traite l'exception.

Exemple :

```cpp
try
{
    if (grade < 1)
        throw std::exception();
}
catch (std::exception &e)
{
    std::cout << e.what() << std::endl;
}
```

On peut également créer ses propres exceptions en héritant de `std::exception`.

```cpp
class GradeTooHighException : public std::exception
{
public:
    const char* what() const throw();
};
```

Puis définir le message retourné :

```cpp
const char* GradeTooHighException::what() const throw()
{
    return ("Grade is too high");
}
```

**À retenir :** `throw` signale une erreur et `catch` permet de la récupérer. Les exceptions évitent de devoir gérer chaque erreur avec des valeurs de retour particulières.

## 2. Les classes qui collaborent entre elles

Une classe peut recevoir un objet d'une autre classe en paramètre.

Par exemple, une fonction peut recevoir un `Bureaucrat` pour vérifier s'il possède le grade nécessaire pour signer un formulaire.

```cpp
void beSigned(const Bureaucrat &bureaucrat);
```

Ici, on utilise une référence constante :

- `&` évite de copier l'objet.
- `const` garantit que la fonction ne modifie pas le bureaucrate.

C'est une pratique importante lorsqu'on travaille avec plusieurs classes.

## 3. Les classes abstraites (`AForm`)

Une classe abstraite sert de modèle à plusieurs classes dérivées.

Elle ne peut pas être instanciée directement.

Pour créer une classe abstraite, on utilise une fonction virtuelle pure :

```cpp
virtual void executeAction() const = 0;
```

Les classes filles doivent ensuite implémenter cette fonction.

Exemple :

```cpp
class AForm
{
public:
    virtual void executeAction() const = 0;
    virtual ~AForm();
};
```

Une classe dérivée peut définir son propre comportement :

```cpp
class ShrubberyCreationForm : public AForm
{
public:
    void executeAction() const;
};
```

**À retenir :** une classe abstraite définit une structure commune et impose certaines fonctions aux classes qui en héritent.

## 4. Les fonctions virtuelles et le polymorphisme

Le polymorphisme permet de manipuler plusieurs types d'objets à travers un pointeur ou une référence vers leur classe mère.

```cpp
AForm* form = new ShrubberyCreationForm("home");

form->executeAction();

delete form;
```

Même si le pointeur est de type `AForm*`, c'est la fonction de `ShrubberyCreationForm` qui sera appelée.

C'est rendu possible par le mot-clé `virtual`.

On utilise également le destructeur virtuel pour garantir la bonne destruction des objets dérivés.

## 5. Les fonctions de création d'objets

Le CPP05 introduit également une classe capable de créer différents objets selon une information reçue.

Par exemple, un `Intern` peut créer plusieurs types de formulaires à partir d'une chaîne de caractères.

```cpp
AForm* form = intern.makeForm("robotomy request", "Bender");
```

La fonction retourne un pointeur vers la classe mère `AForm`, mais l'objet créé peut être une classe dérivée.

Cela permet de centraliser la création des objets et d'éviter de répéter leur construction partout dans le programme.

On découvre notamment l'utilisation de fonctions comme pointeurs :

```cpp
typedef AForm* (*FormCreator)(const std::string&);
```

Cela permet de stocker et d'appeler différentes fonctions de création à travers une même interface.

## 6. Les classes qui possèdent des attributs constants

Le module réutilise également les attributs `const`.

Exemple :

```cpp
class Bureaucrat
{
private:
    const std::string name;
    int grade;
};
```

Un attribut constant doit être initialisé dans la liste d'initialisation du constructeur.

```cpp
Bureaucrat::Bureaucrat(const std::string& name, int grade)
    : name(name), grade(grade)
{
}
```

Il ne peut pas être modifié ensuite.

Cela a une conséquence importante sur l'opérateur d'affectation : on ne peut pas réaffecter un attribut `const`.

## Ce qu'il faut retenir

| Notion | Utilité |
|---|---|
| `try` | Encadre du code susceptible de provoquer une exception |
| `throw` | Déclenche une exception |
| `catch` | Récupère une exception |
| `std::exception` | Classe de base des exceptions standard |
| `what()` | Retourne le message d'une exception |
| `const T&` | Passe un objet sans le copier ni le modifier |
| Classe abstraite | Définit un modèle qui ne peut pas être instancié |
| Fonction virtuelle pure | Impose une fonction aux classes dérivées |
| Pointeur de fonction | Permet de stocker et appeler une fonction |
| Liste d'initialisation | Initialise les attributs, notamment les attributs `const` |

## Conclusion

Le CPP05 apprend à construire des programmes plus robustes et mieux organisés.

On découvre comment gérer les erreurs, faire collaborer plusieurs classes, imposer des comportements avec les classes abstraites et centraliser la création d'objets.

Ces notions seront réutilisées dans les prochains modules C++.