# CPP05 - Guide des notions du module

![C++98](https://img.shields.io/badge/C%2B%2B-98-blue.svg)
![Module](https://img.shields.io/badge/42-CPP05-black.svg)
![Notions](https://img.shields.io/badge/notions-exceptions%20%7C%20classes%20abstraites%20%7C%20fabrique-purple.svg)

Bob a le droit de signer un formulaire. Peut-il aussi l’exécuter ? Avec un grade de **145**, il peut signer une demande de plantation, mais son exécution exige un grade de **137**. Cet exemple résume les quatre exercices du module.

> [!NOTE]
> CPP04 utilisait une méthode virtuelle pour faire réagir différents animaux. Ici, le même mécanisme permet à trois formulaires de réaliser trois actions différentes après des vérifications communes.

## Sommaire

| Exercice | Notion | Question à savoir expliquer |
|---|---|---|
| [ex00](#1-bureaucrat) | Exceptions | Pourquoi une promotion diminue-t-elle le nombre ? |
| [ex01](#2-form) | Références et `const` | Quel objet change quand Bob signe ? |
| [ex02](#3-aform) | Polymorphisme | Qui vérifie les droits et qui réalise l’action ? |
| [ex03](#4-intern) | Fabrique | Qui choisit la classe et qui détruit l’objet ? |
| [Mémo](#mémo-pour-lévaluation) | Révision | Comment suivre un appel de bout en bout ? |

## Compilation et utilisation

Depuis `Module05/`, chaque ligne compile et lance un exercice dans son propre dossier. Les parenthèses permettent de revenir automatiquement au dossier du module.

```bash
(cd ex00 && make && ./bureaucrat)
(cd ex01 && make && ./form)
(cd ex02 && make && ./forms)
(cd ex03 && make && ./intern)
```

Les Makefiles utilisent `c++ -Wall -Wextra -Werror -std=c++98`. Pour reconstruire un exercice, lance par exemple `make -C ex02 re`. Pour supprimer ses objets et son exécutable, utilise `make -C ex02 fclean`.

> [!TIP]
> Les deux derniers programmes écrivent `garden_shrubbery` dans leur répertoire de travail. Après le test, ouvre [le code qui dessine l’arbre](ex02/ShrubberyCreationForm.cpp) et compare-le avec `cat ex02/garden_shrubbery`.

---

## 1. Bureaucrat

À lire dans [Bureaucrat.hpp](ex00/Bureaucrat.hpp), [Bureaucrat.cpp](ex00/Bureaucrat.cpp) et [les tests](ex00/main.cpp).

### Un grade qui fonctionne à l’envers

```text
Plus d’autorité                           Moins d’autorité
       1 ← 2 ← 3  ·················  148 → 149 → 150
         promotion                       rétrogradation
```

`incrementGrade()` fait passer Bob de 2 à 1. Si on recommence, la méthode lève une exception **avant** de modifier le grade. Bob garde donc le grade 1. À l’autre extrémité, `decrementGrade()` refuse de dépasser 150.

| Opération | Résultat |
|---|---|
| Construire un bureaucrate de grade 0 | `GradeTooHighException` |
| Construire un bureaucrate de grade 151 | `GradeTooLowException` |
| Copier Bob de grade 42 avec `Bureaucrat copy(bob)` | La copie a le même nom et le même grade |
| Affecter `alice = bob` | Alice garde son nom constant et reçoit le grade 42 |

### Du `throw` au `catch`

```cpp
try
{
    Bureaucrat bob("Bob", 0);
}
catch (const std::exception &e)
{
    std::cout << "Error: " << e.what() << std::endl;
}
```

```text
grade < 1
   └── throw GradeTooHighException()
         └── la construction de Bob s’interrompt
               └── catch (const std::exception &e)
                     └── e.what() appelle la version de GradeTooHighException
```

`e` est une référence vers l’exception. La capture par référence conserve le type réel de l’objet et `what()` est virtuelle. L’affichage obtenu est donc le suivant.

```text
Error: Grade too high: minimum grade is 1.
```

Dans `const char *what() const throw()`, le premier `const` protège les caractères du message. Le second s’applique à l’objet exception. En C++98, `throw()` indique que la méthode ne doit laisser sortir aucune exception.

---

## 2. Form

[Form.cpp](ex01/Form.cpp) définit les règles du contrat. [Bureaucrat.cpp](ex01/Bureaucrat.cpp) décrit la tentative et affiche son résultat.

```cpp
const Bureaucrat bob("Bob", 30);
Form contract("Contract", 50, 25);
bob.signForm(contract);
```

Le constructeur vérifie que les **deux seuils** sont dans l’intervalle de 1 à 150. La signature vérifie ensuite une autre condition, `grade du signataire <= seuil de signature`.

| Personne | Grade | Test pour signer | Résultat sur un nouveau contrat |
|---|---:|---|---|
| Bob | 30 | `30 <= 50` | Signé |
| Alice | 70 | `70 <= 50` | Refusé |
| Lola | 50 | `50 <= 50` | Signé |

Le grade 70 d’Alice est valide. Son autorité est simplement insuffisante pour ce contrat. Le seuil 25 servira à l’exécution dans l’exercice suivant.

### Pourquoi le `const` change-t-il de place ?

| Classe | Déclaration de la méthode |
|---|---|
| `Bureaucrat` | `void signForm(Form &form) const;` |
| `Form` | `void beSigned(const Bureaucrat &bureaucrat);` |

Dans `signForm`, `this` désigne le bureaucrate, qui reste intact. Le formulaire arrive par référence modifiable. Dans `beSigned`, `this` désigne le formulaire, qui peut mettre `_isSigned` à `true`. Le bureaucrate arrive en lecture seule.

---

## 3. AForm

[La classe abstraite AForm](ex02/AForm.hpp) impose une action à chaque classe dérivée avec `virtual void performAction() const = 0;`. Elle centralise les contrôles dans [execute()](ex02/AForm.cpp).

```mermaid
flowchart TD
    A["Bureaucrat appelle executeForm"] --> B["AForm vérifie la signature"]
    B -->|Non signé| C["NotSignedException"]
    B -->|Signé| D{"Grade suffisant ?"}
    D -->|Non| E["GradeTooLowException"]
    D -->|Oui| F["performAction de la classe concrète"]
```

| Formulaire | Signer | Exécuter | Effet |
|---|---:|---:|---|
| [ShrubberyCreationForm](ex02/ShrubberyCreationForm.cpp) | 145 | 137 | Dessine deux arbres en ASCII dans `<cible>_shrubbery` |
| [RobotomyRequestForm](ex02/RobotomyRequestForm.cpp) | 72 | 45 | Affiche le bruit de perceuse puis tire le résultat au hasard |
| [PresidentialPardonForm](ex02/PresidentialPardonForm.cpp) | 25 | 5 | Annonce la grâce de la cible par Zaphod Beeblebrox |

Dans [le scénario de l’arbre](ex02/main.cpp), Alice, de grade 1, échoue d’abord car le formulaire attend sa signature. Bob, de grade 145, signe puis échoue à l’exécution. Lola, de grade 137, réussit à la limite exacte.

> [!IMPORTANT]
> Une robotomie peut afficher `Robotomy failed for Bender.` puis un message d’exécution réussie. Le bureaucrate a exécuté l’action autorisée. Le tirage `std::rand() % 2` détermine le résultat de cette tentative. Dix essais ne garantissent pas cinq réussites.

---

## 4. Intern

[Intern::makeForm()](ex03/Intern.cpp) associe chaque nom à une fonction de création. Le même indice relie les deux tableaux.

| `names[i]` | `creators[i]` | Objet construit |
|---|---|---|
| `"shrubbery creation"` | `createShrubbery` | `ShrubberyCreationForm` |
| `"robotomy request"` | `createRobotomy` | `RobotomyRequestForm` |
| `"presidential pardon"` | `createPardon` | `PresidentialPardonForm` |

```cpp
typedef AForm *(*Creator)(const std::string &);
```

`Creator` désigne un pointeur vers une fonction qui reçoit la cible et renvoie un `AForm*`. L’appel `creators[i](target)` construit le bon objet. Le stagiaire crée le formulaire et le bureaucrate le signe ou l’exécute.

```cpp
const Intern intern;
const Bureaucrat bob("Bob", 1);
AForm *form = intern.makeForm("robotomy request", "Bender");
if (form)
{
    bob.signForm(*form);
    bob.executeForm(*form);
    delete form;
}
```

Pour un nom inconnu, la fabrique affiche une erreur et retourne `0`. Pour une création réussie, [l’appelant](ex03/main.cpp) libère l’objet obtenu avec `new`. Le destructeur virtuel de `AForm` permet de détruire la classe concrète à travers ce pointeur.

## Mémo pour l’évaluation

| Si on te demande… | Point à montrer dans le code |
|---|---|
| Comment protéger un grade valide ? | Vérifier les bornes avant de modifier `_grade` |
| Qui décide de la signature ? | `beSigned()` vérifie le grade et modifie le formulaire |
| Où intervient le polymorphisme ? | `execute()` appelle la méthode virtuelle pure `performAction()` |
| Où est le `delete` ? | Dans `testForm()` après l’utilisation du formulaire |
