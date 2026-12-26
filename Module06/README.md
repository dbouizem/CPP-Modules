# CPP06 - Guide des notions du module

![C++98](https://img.shields.io/badge/C%2B%2B-98-blue.svg)
![Module](https://img.shields.io/badge/42-CPP06-black.svg)
![Notions](https://img.shields.io/badge/notions-static_cast%20%7C%20reinterpret_cast%20%7C%20dynamic_cast-purple.svg)

Que fait C++ quand on lui demande de convertir `65.5` en entier, de représenter une adresse par un nombre ou de retrouver le type d’un objet ? Ces trois opérations correspondent aux trois exercices du module.

> [!NOTE]
> Pour choisir un cast, commence par préciser ce que tu veux obtenir. Une valeur numérique, une adresse et un accès à un objet dérivé ont des contraintes différentes.

## Sommaire

| Exercice | Outil principal | Question |
|---|---|---|
| [ex00](#1-scalarconverter) | `static_cast` | La valeur est-elle représentable dans le type cible ? |
| [ex01](#2-serializer) | `reinterpret_cast` | Retrouve-t-on la même adresse après l’aller-retour ? |
| [ex02](#3-identifier-le-type-réel) | `dynamic_cast` | Un objet vu comme `Base` est-il un `A`, un `B` ou un `C` ? |
| [Mémo](#mémo-pour-lévaluation) | Cas limites | Que se passe-t-il quand une conversion échoue ? |

## Compilation et utilisation

Depuis `Module06/`, chaque exercice se compile séparément en C++98 avec `-Wall -Wextra -Werror`.

```bash
make -C ex00
make -C ex01
make -C ex02
./ex00/convert 65.5f
./ex01/serializer
./ex02/base
```

Pour exécuter les tests intégrés du convertisseur, utilise `./ex00/convert --test`. Pour recompiler cet exercice ou supprimer les fichiers produits, utilise `make -C ex00 re` ou `make -C ex00 fclean`.

---

## 1. ScalarConverter

[ScalarConverter.hpp](ex00/ScalarConverter.hpp) déclare une méthode publique `static`. On peut donc appeler `ScalarConverter::convert("65.5f")` sans créer d’objet. Les constructeurs sont privés.

### Comment passer du texte à une valeur ?

Les arguments de `main` sont des chaînes de caractères. [Le convertisseur](ex00/ScalarConverter.cpp) examine d’abord l’écriture du littéral. Le suffixe `f` de `65.5f` lui indique de commencer par une lecture en `float`.

```text
"65.5f"  →  detectType  →  FLOAT  →  strtof  →  65.5f
                                                   │
                ┌───────────────┬──────────────┬────┘
                ▼               ▼              ▼
           char 'A'          int 65       double 65.5
```

| Entrée | Chemin suivi | Détail à observer |
|---|---|---|
| `a` | `convertChar` | Sur cette machine, le code ASCII de `a` est 97 |
| `0` | `convertInt` | Le caractère de code 0 existe et ne s’affiche pas |
| `65.5f` | `convertFloat` | La partie fractionnaire disparaît lors de la conversion en entier |
| `-4.2` | `convertDouble` | La troncature vers zéro donne `-4` |
| `nan`, `+inff` | `handleSpecial` | Les représentations entières sont impossibles |
| `42abc` | `INVALID` | La méthode lance `std::invalid_argument` |

Le résultat de `./ex00/convert 65.5f` permet de suivre les quatre conversions.

```text
char: 'A'
int: 65
float: 65.5f
double: 65.5
```

### Que garantit `static_cast` ?

```cpp
double value = 65.5;
int number = static_cast<int>(value);
char letter = static_cast<char>(number);
```

Le cast exprime la conversion demandée. Pour un flottant converti en entier, le programme vérifie d’abord que la valeur tronquée tient dans la destination. Si elle est hors limites, effectuer directement le cast aurait un comportement indéfini.

- `Non displayable` indique qu’un caractère existe dans le type `char` et que `std::isprint` le considère comme non imprimable.
- `impossible` indique que le programme ne peut pas produire la représentation demandée.

> [!TIP]
> Compare `2147483648` et `2147483648.0` sur une machine avec des `int` de 32 bits. Le point change le type de départ.

```bash
./ex00/convert 2147483648
./ex00/convert 2147483648.0
./ex00/convert nan
./ex00/convert --test
```

Le premier littéral dépasse le type initial `int`. Par convention, le projet affiche alors quatre fois `impossible`. Le second est lu en `double`. Ses conversions en `char` et en `int` échouent, ses représentations en `float` et en `double` restent possibles.

Le [mode de test](ex00/main.cpp) capture les quatre lignes de sortie et les compare aux chaînes attendues. Il couvre aussi les arrondis, les valeurs spéciales et les syntaxes invalides.

---

## 2. Serializer

Dans [Data.hpp](ex01/Data.hpp), `Data` contient un identifiant et un nom. [Serializer.cpp](ex01/Serializer.cpp) transforme le pointeur en un entier capable de représenter une adresse, puis refait le chemin inverse.

```cpp
Data data;
data.id = 42;
data.name = "Bob";

uintptr_t raw = Serializer::serialize(&data);
Data *result = Serializer::deserialize(raw);
```

```text
&data ─── serialize ───► raw ─── deserialize ───► result
  │                                                  │
  └──────────────────► Data {42, "Bob"} ◄────────────┘
```

Les deux opérations sont `reinterpret_cast<uintptr_t>(ptr)` et `reinterpret_cast<Data *>(raw)`. La conversion inverse vers le même type de pointeur permet de récupérer son adresse.

### Comment vérifier le résultat ?

1. [Le main](ex01/main.cpp) crée `data` comme variable locale.
2. Il compare `result` à `&data`. Les deux adresses doivent être identiques.
3. Il lit `result->id` et `result->name`. On retrouve `42` et `Bob`.

L’adresse peut changer d’une exécution à l’autre. L’entier affiché représente le pointeur dans le processus courant. Il ne contient ni le texte de `name` ni les octets de `Data`.

> [!WARNING]
> Le pointeur restauré reste utilisable pendant la durée de vie de `data`. Ici, `data` est une variable locale. Faire `delete result` serait une erreur. Pour sauvegarder l’objet dans un fichier, il faudrait enregistrer ses champs.

---

## 3. Identifier le type réel

[Base](ex02/Base.hpp) possède un destructeur virtuel. Elle est donc polymorphe. [generate()](ex02/main.cpp) construit aléatoirement un `A`, un `B` ou un `C` et renvoie un `Base*`.

```mermaid
flowchart TD
    G["generate()"] --> P["Base* ptr"]
    P --> O["Exemple avec un objet B"]
    O --> A["identify(ptr)"]
    O --> R["identify(*ptr)"]
    A --> X["Test A* renvoie 0 puis B* réussit"]
    R --> Y["Test A& lance une exception puis B& réussit"]
```

Le **type statique** de `ptr` est `Base*`. Le **type dynamique** de l’objet pointé est ici `B`. Le RTTI (*Run-Time Type Information*) permet de vérifier à l’exécution si la conversion demandée est possible.

| Test sur un objet `B` | Résultat |
|---|---|
| `dynamic_cast<A *>(ptr)` | Pointeur nul |
| `dynamic_cast<B *>(ptr)` | Pointeur vers le `B` |
| `dynamic_cast<A &>(*ptr)` | Exception `std::bad_cast` |
| `dynamic_cast<B &>(*ptr)` | Référence sur le même `B` |

Une référence doit désigner un objet. Un échec est donc signalé par une exception, interceptée ici via `const std::exception &`. Le code passe alors au type suivant.

```cpp
Base *ptr = generate();
identify(ptr);
identify(*ptr);
delete ptr;
```

Les deux appels examinent le même objet. Pour chacun des dix essais, les lignes `Pointer` et `Reference` doivent annoncer la même lettre. Le destructeur virtuel assure la destruction correcte de l’objet créé par `new` à travers le pointeur `Base*`.

## Mémo pour l’évaluation

| Question | Réponse courte |
|---|---|
| Pourquoi `static_cast<int>(-4.2)` donne-t-il `-4` ? | La conversion tronque vers zéro |
| Pourquoi vérifier les limites avant un cast numérique ? | Une conversion hors plage peut avoir un comportement indéfini |
| Que conserve `uintptr_t` ? | Une représentation entière de l’adresse |
| Pourquoi `delete ptr` en ex02 et aucun `delete result` en ex01 ? | Seul `generate()` alloue ici un objet avec `new` |
| Comment reconnaître un échec de `dynamic_cast` ? | Pointeur nul ou exception selon la cible |
