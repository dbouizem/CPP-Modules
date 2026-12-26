# CPP08 - Guide des notions du module

![C++98](https://img.shields.io/badge/C%2B%2B-98-blue.svg)
![Module](https://img.shields.io/badge/42-CPP08-black.svg)
![Notions](https://img.shields.io/badge/notions-STL%20%7C%20conteneurs%20%7C%20it%C3%A9rateurs%20%7C%20algorithmes-purple.svg)

Comment retrouver la première occurrence de `30` dans un tableau dynamique, une liste et une file à double entrée avec le même code ? La **STL** (*Standard Template Library*) permet d’exprimer cette recherche avec une paire d’itérateurs.

> [!NOTE]
> CPP07 introduisait les templates. CPP08 les utilise pour écrire des fonctions qui travaillent avec plusieurs conteneurs, puis pour rendre une pile parcourable.

## Sommaire

| Section | Notion | Question à savoir expliquer |
|---|---|---|
| [Les bases de la STL](#les-bases-de-la-stl) | Conteneur, itérateur, algorithme | Pourquoi la fin de la plage est-elle exclue ? |
| [ex00](#1-easyfind) | `std::find` | Que reçoit-on si la valeur apparaît deux fois ? |
| [ex01](#2-span) | Tri, minimum et maximum | Pourquoi les voisins suffisent-ils pour le plus petit écart ? |
| [ex02](#3-mutantstack) | Adaptateur de conteneur | Comment parcourir une pile sans la vider ? |
| [Mémo](#mémo-pour-lévaluation) | Révision | Quel outil utiliser pour chaque opération ? |

## Compilation et utilisation

Depuis `Module08/`, chaque exercice se compile en C++98 avec `-Wall -Wextra -Werror`.

```bash
(cd ex00 && make && ./easyfind)
(cd ex01 && make && ./span)
(cd ex02 && make && ./mutantstack)
```

Pour reconstruire `Span`, utilise `make -C ex01 re`. La commande `make -C ex01 fclean` enlève les objets et l’exécutable de cet exercice.

## Les bases de la STL

Un **conteneur** stocke les valeurs. Un **itérateur** désigne une position et permet de se déplacer. Un **algorithme** travaille sur une plage délimitée par deux itérateurs.

```text
           begin()                               end()
              ↓                                    ↓
            [10]   [20]   [30]   [40]   [30]   [50]  ·
              └──────────── éléments accessibles ───┘
```

La notation `[first, last)` signifie que `first` est inclus et `last` exclu. Sur un conteneur vide, `begin() == end()`. On peut comparer un itérateur à `end()`, mais le déréférencer avec `*end()` serait invalide.

| Conteneur | Stockage usuel | Déplacement |
|---|---|---|
| `std::vector<int>` | Tableau contigu | Accès direct par indice |
| `std::deque<int>` | Plusieurs blocs | Accès direct et ajouts aux deux extrémités |
| `std::list<int>` | Nœuds doublement chaînés | Avancer avec `++it` ou reculer avec `--it` |

Une liste ne propose pas `numbers[i]`. Un algorithme qui avance avec `++it` peut fonctionner dans les trois cas.

---

## 1. easyfind

[La fonction template](ex00/easyfind.hpp) reçoit un conteneur modifiable et une valeur entière. Elle renvoie un itérateur vers la première occurrence.

```cpp
template <typename T>
typename T::iterator easyfind(T &numbers, int target)
{
    typename T::iterator it;
    it = std::find(numbers.begin(), numbers.end(), target);
    if (it == numbers.end())
        throw std::runtime_error("Value not found");
    return it;
}
```

### Pourquoi écrire `typename` deux fois ?

Dans `template <typename T>`, on déclare un paramètre de type. Dans `typename T::iterator`, on indique au compilateur que le nom `iterator` dépend de `T` et désigne un type.

Si `T` vaut `std::list<int>`, la fonction renvoie un `std::list<int>::iterator`. Après une recherche réussie, `*it` lit la valeur et `std::distance(numbers.begin(), it)` donne sa position à partir de zéro.

[Le programme de test](ex00/main.cpp) utilise la suite `10 20 30 40 30 50`.

| Recherche | Résultat | Pourquoi ? |
|---|---|---|
| `30` dans le vector | Position 2 | La première occurrence arrête la recherche |
| `10` dans la liste | Position 0 | L’élément est au début |
| `50` dans le deque | Position 5 | Le dernier élément fait partie de la plage |
| `99` dans le vector | `Value not found` | `std::find` atteint la fin |
| `10` après `l.clear()` | `Value not found` | La plage est vide |

La recherche peut parcourir les `n` éléments. Le calcul de distance est direct pour `vector` et `deque`. Dans une liste, il faut avancer de nœud en nœud.

---

## 2. Span

[Span](ex01/Span.hpp) est une classe du projet qui stocke jusqu’à `_maxSize` entiers dans `_numbers`. Un *span* désigne ici l’écart entre deux nombres.

Dans [le main](ex01/main.cpp), on crée `Span sp(5)` puis on insère `6, 3, 17, 9, 11`. Les deux premières lignes affichées sont `2` et `14`. Voici comment [Span.cpp](ex01/Span.cpp) retrouve ces deux résultats.

### Plus petit écart

```text
Ordre initial       6    3   17    9   11
Copie triée         3    6    9   11   17
                      +3   +3   +2   +6
                                 ↑
                           plus petit écart
```

`shortestSpan()` copie le vector et trie la copie avec `std::sort`. Pour deux valeurs non voisines dans le tableau trié, leur écart est la somme de plusieurs écarts positifs ou nuls. Au moins un de ces écarts est aussi petit. Il suffit donc de comparer les voisins.

Deux valeurs identiques deviennent voisines après le tri et donnent un écart de zéro. L’ordre du conteneur d’origine reste intact.

### Plus grand écart

`longestSpan()` appelle `std::min_element` et `std::max_element`. Les deux fonctions renvoient des itérateurs. On utilise `*` pour lire les valeurs.

```text
minimum = 3       maximum = 17
longestSpan = 17 - 3 = 14
```

La recherche des extrêmes prend deux parcours linéaires. Pour le plus petit écart, le tri de la copie représente l’essentiel du coût, en moyenne `O(n log n)` comparaisons.

> [!IMPORTANT]
> Sur 32 bits, `INT_MAX - INT_MIN` vaut mathématiquement 4 294 967 295. Ce résultat dépasse un `int`. Le code convertit les deux opérandes en `unsigned int` **avant** la soustraction. Pour ces valeurs ordonnées, le calcul non signé donne l’écart attendu.

### Ajouter 10 000 nombres

```cpp
Span large(10000);
std::vector<int> numbers;
for (int i = 0; i < 10000; ++i)
    numbers.push_back(i);
large.addRange(numbers.begin(), numbers.end());
```

`addRange` mesure la plage avec `std::distance`, vérifie la place restante puis utilise `insert`. Comme cette version parcourt potentiellement la plage deux fois, il faut des itérateurs qui permettent plusieurs parcours, comme ceux du vector utilisé ici.

| Situation | Comportement |
|---|---|
| Ajouter un sixième nombre dans `Span(5)` déjà plein | `Span is full` |
| Ajouter une plage trop grande | `Not enough space in Span` |
| Demander un écart avec zéro ou un seul nombre | `Not enough numbers` |
| Utiliser tous les entiers de 0 à 9 999 | Écart minimal 1, maximal 9 999 |

---

## 3. MutantStack

`std::stack` est un **adaptateur de conteneur**. Il expose les opérations d’une pile. Le dernier élément ajouté est le premier retiré, selon le principe LIFO (*Last In, First Out*).

[MutantStack.hpp](ex02/MutantStack.hpp) hérite de `std::stack<T>`. La classe accède au conteneur sous-jacent protégé `c`, un `std::deque<T>` par défaut.

```cpp
typedef typename std::stack<T>::container_type::iterator iterator;

iterator begin()
{
    return this->c.begin();
}
```

`container_type` désigne le type du conteneur utilisé par l’adaptateur. Le préfixe `this->` aide le compilateur à retrouver `c` dans la classe de base qui dépend de `T`. Les surcharges constantes renvoient un `const_iterator` pour permettre une lecture seule.

### Pourquoi le dernier nombre affiché est-il 0 ?

[Le main](ex02/main.cpp) empile 5 puis 17. `top()` lit 17. `pop()` le retire et `size()` vaut alors 1. On empile ensuite 3, 5, 737 et 0.

```text
Fond de la pile                         Sommet
      ↓                                    ↓
     [5] ──── [3] ──── [5] ──── [737] ──── [0]
      └────────── parcours begin() vers end() ──►

Lecture par itérateurs     5  3  5  737  0
Retraits successifs        0  737  5  3  5
```

Les itérateurs visitent les éléments dans l’ordre du conteneur sous-jacent. La pile garde ses cinq valeurs pendant le parcours. Le programme refait les mêmes opérations avec une `std::list<int>` pour comparer les affichages.

## Mémo pour l’évaluation

| Besoin | Outil | Point de vigilance |
|---|---|---|
| Retrouver la première valeur | `std::find` | Vérifier le résultat avant `*it` |
| Mesurer une plage | `std::distance` | Le coût dépend de l’itérateur |
| Trouver le plus petit écart | `std::sort` puis voisins | Utiliser une copie pour conserver l’original |
| Trouver le plus grand écart | `min_element` et `max_element` | Au moins deux valeurs |
| Lire une pile sans la vider | `MutantStack::begin()` et `end()` | Le sommet correspond au dernier élément du parcours |
