# CPP09 - Guide des notions du module

![C++98](https://img.shields.io/badge/C%2B%2B-98-blue.svg)
![Module](https://img.shields.io/badge/42-CPP09-black.svg)
![Notions](https://img.shields.io/badge/notions-STL%20%7C%20map%20%7C%20pile%20%7C%20tri-purple.svg)

Quel conteneur choisir quand on doit retrouver un cours historique, calculer une expression ou trier 3 000 entiers ? CPP09 reprend les outils de la STL de CPP08 et les applique à trois problèmes distincts.

> [!NOTE]
> Chaque exercice utilise des conteneurs différents. Pour RPN, le choix explicite de `std::list<int>` comme support de la pile laisse `std::deque` disponible pour le dernier exercice.

## Sommaire

| Exercice | Conteneur | Opération essentielle |
|---|---|---|
| [ex00 · Bitcoin Exchange](#1-bitcoin-exchange) | `std::map<std::string, double>` | Retrouver la dernière date connue à une date donnée |
| [ex01 · RPN](#2-rpn) | `std::stack<int, std::list<int> >` | Dépiler les deux derniers opérandes dans le bon ordre |
| [ex02 · PmergeMe](#3-pmergeme) | `std::vector` et `std::deque` | Insérer chaque élément dans une zone délimitée |
| [Tests](#tests-et-révision) | Cas limites | Vérifier les résultats indépendamment du programme |

## Compilation et utilisation

Depuis `Module09/`, chaque exercice se compile avec `c++ -Wall -Wextra -Werror -std=c++98`. Les parenthèses limitent le changement de répertoire à la commande en cours.

```bash
(cd ex00 && make && ./btc input.txt)
(cd ex01 && make && ./RPN "8 9 * 9 - 9 - 9 - 4 - 1 +")
(cd ex02 && make && ./PmergeMe 9 3 2 5 8 1 7 4 6)
```

Pour reconstruire un exercice, utilise par exemple `make -C ex02 re`. La commande `make -C ex02 fclean` enlève ses objets et son exécutable.

> [!IMPORTANT]
> Seul `btc` utilise [data.csv](ex00/data.csv). Il cherche ce fichier dans le répertoire courant. Lance-le depuis `ex00/` pour que le chemin fonctionne.

---

## 1. Bitcoin Exchange

[Le programme](ex00/main.cpp) charge une base de taux, puis traite les lignes du [fichier d’entrée](ex00/input.txt). Pour chaque date, il multiplie la quantité de bitcoins par le taux disponible à cette date.

| Fichier | En-tête | Exemple |
|---|---|---|
| Base des taux | `date,exchange_rate` | `2011-01-07,0.32` |
| Demandes | `date \| value` | `2011-01-09 \| 1` |

### Pourquoi une map ?

Une `std::map` associe une clé unique à une valeur. Dans [BitcoinExchange.hpp](ex00/BitcoinExchange.hpp), le type `Rates` associe une date à un taux.

```cpp
typedef std::map<std::string, double> Rates;
Rates rates;
rates["2011-01-10"] = 0.33;
rates["2011-01-07"] = 0.32;
```

Le parcours commence par le 7 janvier parce que les clés sont ordonnées. Le format fixe `AAAA-MM-JJ` permet de comparer les dates comme des chaînes dans le même ordre que le calendrier. Le moment de l’insertion n’intervient pas.

Dans [loadRates()](ex00/BitcoinExchange.cpp), une map locale reçoit les taux. Le programme appelle `_rates.swap(rates)` après avoir vérifié le fichier. Une erreur de lecture laisse les anciens taux intacts.

### Comment traiter une date absente ?

Le 9 janvier 2011 ne figure pas dans le CSV. Le 7 et le 10 janvier l’encadrent.

```text
Date          2011-01-07          2011-01-09          2011-01-10
Taux             0.32              demandé               0.33
                   ↑                                       ↑
                   └────────────── --it ──────────────── upper_bound
```

```cpp
Rates::const_iterator it = _rates.upper_bound(date);
if (it == _rates.begin())
    throw std::runtime_error("Error: no rate available for " + date);
--it;
return it->second;
```

1. `upper_bound` trouve la première clé **strictement supérieure** à la date demandée. La recherche prend `O(log n)` comparaisons pour `n` dates.
2. Si le résultat est `begin()`, aucun taux ne convient. Reculer serait invalide.
3. Sinon, `--it` donne la dernière date inférieure ou égale à la demande. `it->first` contient cette date et `it->second` le taux.

| Date demandée | Taux retenu | Pourquoi ? |
|---|---:|---|
| 2011-01-07 | 0.32 | La date exacte existe |
| 2011-01-09 | 0.32 | Le dernier taux disponible est celui du 7 |
| 2011-01-10 | 0.33 | La date exacte existe |

Si la date est postérieure à la dernière clé, `upper_bound` retourne `end()`. La base chargée étant non vide, reculer donne alors son dernier taux.

### Que se passe-t-il en cas d’erreur ?

`isValidDate` vérifie le format et les jours du mois. Pour février, une année divisible par 4 est bissextile, sauf les multiples de 100 qui ne sont pas divisibles par 400. L’année 2000 accepte le 29 février, 1900 le refuse.

`parseAmount` accepte une quantité de 0 à 1 000 inclus, éventuellement décimale. Une ligne invalide est signalée sur `std::cerr`, puis la lecture continue. Un fichier inaccessible ou un mauvais en-tête interrompt le traitement.

---

## 2. RPN

Dans la notation polonaise inversée (*Reverse Polish Notation*), l’opérateur suit ses deux opérandes. Les guillemets transmettent toute l’expression au programme dans **un seul argument** et protègent `*` de l’expansion du shell.

```bash
./ex01/RPN "8 3 - 2 *"
```

[La classe RPN](ex01/RPN.hpp) utilise une pile LIFO. Le dernier nombre empilé est le premier récupéré. [evaluate()](ex01/RPN.cpp) lit les éléments séparés par des espaces avec `std::istringstream`.

| Élément lu | Action | Pile, sommet à droite |
|---|---|---|
| `8` | Empiler 8 | `[8]` |
| `3` | Empiler 3 | `[8, 3]` |
| `-` | Calculer `8 - 3` | `[5]` |
| `2` | Empiler 2 | `[5, 2]` |
| `*` | Calculer `5 * 2` | `[10]` |

### Pourquoi dépiler la droite en premier ?

```cpp
long right = _numbers.top();
_numbers.pop();
long left = _numbers.top();
_numbers.pop();
```

`top()` lit le sommet et `pop()` le retire. Dans `8 3 -`, le sommet est 3. Inverser les deux opérandes donnerait `-5` au lieu de `5`. La division dépend aussi de cet ordre.

Le programme accepte les chiffres de 0 à 9 comme opérandes. Un résultat intermédiaire peut dépasser 9 ou devenir négatif. Les calculs sont entiers. Sur le système Linux 64 bits utilisé ici, le type `long` permet de calculer avec une plage plus large avant la vérification des limites de `int`.

| Expression | Résultat | Explication |
|---|---|---|
| `"8 9 * 9 - 9 - 9 - 4 - 1 +"` | `42` | Un seul résultat reste sur la pile |
| `"7 2 /"` | `3` | Division entière |
| `"1 +"` | `Error` | Il manque un opérande |
| `"1 2"` | `Error` | Il reste deux valeurs |
| `"8 0 /"` | `Error` | Division par zéro |
| `"12 3 +"` | `Error` | `12` contient deux chiffres |

---

## 3. PmergeMe

[La classe PmergeMe](ex02/PmergeMe.hpp) expose `sortVector` et `sortDeque`. Les deux méthodes repartent des arguments d’origine et appliquent séparément le tri par fusion et insertion de Ford-Johnson.

**Pourquoi trier des indices ?** Si deux nombres valent 5, ils ont des positions d’origine distinctes. Chaque grand peut donc retrouver le petit de sa paire même après plusieurs déplacements. Les doublons sont conservés dans le résultat.

### Suivre un tri sur neuf nombres

```text
Entrée                 9  3  2  5  8  1  7  4  6
Paires ordonnées       (3,9) (2,5) (1,8) (4,7)   6 seul
Grands triés           5  7  8  9
Petits associés        2  4  1  3                 6 seul
Chaîne de départ       2  5  7  8  9
```

[Le code](ex02/PmergeMe.cpp) compare les voisins et stocke `partner[big] = small`. Il trie les grands récursivement. À la remontée, il place le partenaire du plus petit grand au début de la chaîne. On sait déjà que `2 <= 5`.

Pour les éléments restants, trois questions guident chaque insertion.

| Question | Réponse dans le code | Exemple |
|---|---|---|
| Quel élément vient ensuite ? | Ordre dérivé de Jacobsthal | `b₃, b₂, b₅, b₄`, soit `1, 4, 6, 3` |
| Où arrêter la recherche ? | `partnerPos` ou `chain.size()` pour l’élément seul | Le 4 doit être placé avant son partenaire 7 |
| Où insérer dans cette zone ? | Recherche binaire sur `[0, right)` | Après le 1, le 4 s’insère entre 2 et 5 |

```text
Départ              2 5 7 8 9
Insertion de 1      1 2 5 7 8 9
Insertion de 4      1 2 4 5 7 8 9
Insertion de 6      1 2 4 5 6 7 8 9
Insertion de 3      1 2 3 4 5 6 7 8 9
```

Après chaque insertion, les positions des partenaires décalés sont mises à jour. Le tri effectue `O(n log n)` comparaisons entre valeurs. Les déplacements et les mises à jour de `partnerPos` portent ici le coût global à `O(n²)`.

> [!TIP]
> Le [guide détaillé de PmergeMe](ex02/README.md) déroule le même exemple avec les indices réels, la récursion, les bornes de Jacobsthal et les 19 comparaisons effectuées par le tri.

### Pourquoi les temps diffèrent-ils ?

Le `vector` stocke ses valeurs dans un bloc contigu. Le `deque` utilise généralement plusieurs blocs. Tous deux permettent un accès direct par indice. Leur organisation en mémoire et les déplacements pendant les insertions influencent le temps observé.

[Le main](ex02/main.cpp) mesure les deux traitements avec `CLOCK_MONOTONIC`. Chaque durée inclut la conversion des arguments, la préparation des indices, le tri et la reconstruction des valeurs. La vérification avec `std::equal` et l’affichage ont lieu après les deux mesures.

## Tests et révision

### Vérifier 3 000 entiers sous Linux

Après compilation de `ex02`, exécute ce bloc en Bash depuis `Module09/`. Le tri numérique de référence utilise exactement les mêmes nombres que le programme.

```bash
(
    set -e
    mapfile -t input < <(shuf -i 1-100000 -n 3000)
    test "${#input[@]}" -eq 3000
    output=$(./ex02/PmergeMe "${input[@]}")
    actual=$(printf '%s\n' "$output" | sed -n 's/^After: //p')
    expected=$(printf '%s\n' "${input[@]}" | sort -n | paste -sd ' ' -)
    test "$actual" = "$expected"
    echo "OK - 3000 entiers vérifiés"
)
```

`std::equal` confirme que les deux conteneurs donnent les mêmes valeurs. La comparaison avec `sort -n` détecte aussi une erreur que les deux implémentations auraient en commun.

### Mémo pour l’évaluation

| Programme | Cas à expliquer | Règle |
|---|---|---|
| `btc` | Date absente | Prendre le dernier taux connu à cette date |
| `RPN` | Soustraction | Le premier nombre dépilé est l’opérande de droite |
| `PmergeMe` | Nombre impair d’éléments | Insérer le dernier élément sans partenaire sur toute la chaîne |
| `PmergeMe` | Deux valeurs identiques | Les indices d’origine distinguent leurs occurrences |
