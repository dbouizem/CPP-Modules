# PmergeMe · CPP09 · ex02

PmergeMe trie des entiers strictement positifs avec **Ford-Johnson** (*merge-insertion sort*) en C++98. Le programme traite les mêmes arguments avec `std::vector` puis `std::deque`, compare les deux résultats et affiche la durée de chaque traitement.

**Le choix central de cette implémentation est de trier des indices.** Les valeurs restent à leur place pendant les appels récursifs. Chaque nombre garde ainsi son identité, même si sa position change ou si la même valeur apparaît plusieurs fois.

**Trois questions guident chaque insertion.** Jacobsthal choisit le prochain élément. La position de son partenaire fixe la fin de la recherche. La dichotomie trouve ensuite la place où l’insérer.

[Compiler](#compilation-et-utilisation) · [Suivre le tri](#ford-johnson-sur-neuf-nombres) · [Comprendre le coût](#comparaisons-coût-et-chronométrage) · [Tester](#tests-à-reproduire)

## Compilation et utilisation

Depuis `Module09/ex02/`, sous Linux, avec `make` et un compilateur C++98 installé, exécuter les commandes suivantes.

```sh
make
./PmergeMe 9 3 2 5 8 1 7 4 6
```

Exemple de sortie pour les neuf nombres utilisés dans la suite du document. Les temps varient à chaque exécution.

```text
Before: 9 3 2 5 8 1 7 4 6
After: 1 2 3 4 5 6 7 8 9
Time to process a range of 9 elements with std::vector : 21.166 us
Time to process a range of 9 elements with std::deque : 43.162 us
```

### Que fait `make` ?

La compilation transforme chaque fichier source en fichier objet. L’édition de liens rassemble les objets pour créer l’exécutable. Le fichier d’en-tête fournit les déclarations utilisées par les sources. Ce schéma illustre le principe de compilation du projet.

```mermaid
flowchart TD
    A["PmergeMe.hpp"]
    B["main.cpp"]
    C["PmergeMe.cpp"]
    D["obj/main.o"]
    E["obj/PmergeMe.o"]
    F["PmergeMe"]
    A -->|inclusion| B
    A -->|inclusion| C
    B -->|compilation| D
    C -->|compilation| E
    D -->|liaison| F
    E -->|liaison| F
```

Les options de compilation indiquées pour ce [Makefile](Makefile) sont `-Wall -Wextra -Werror -std=c++98`. Les fichiers objets vont dans `obj/`. La cible `make clean` supprime les objets, `make fclean` supprime aussi l’exécutable et `make re` reconstruit le programme.

**Vérification rapide.** Après une compilation réussie, relancer `make` sans modifier les fichiers. Il ne devrait y avoir ni nouvelle compilation ni nouvelle édition de liens. Après modification d’un en-tête, les sources qui en dépendent doivent être recompilées.

### Quels arguments sont acceptés ?

```mermaid
flowchart TD
    A["Argument reçu"]
    B["Uniquement des chiffres ?"]
    C["Valeur de 1 à INT_MAX ?"]
    D["Entier accepté"]
    E["Error"]
    A --> B
    B -->|oui| C
    B -->|non| E
    C -->|oui| D
    C -->|non| E
```

Chaque argument doit être composé uniquement de chiffres et représenter un entier compris entre `1` et `INT_MAX`. Les doublons sont conservés. En cas d’entrée invalide ou d’absence d’arguments, le programme écrit `Error` sur la sortie d’erreur et retourne `1`.

## Où commencer dans le code ?

| Fichier | Ce qu’on y trouve |
|---|---|
| [PmergeMe.hpp](PmergeMe.hpp) | La classe, les deux conteneurs de valeurs, les alias d’indices et les signatures |
| [PmergeMe.cpp](PmergeMe.cpp) | La validation des arguments et les deux implémentations du tri |
| [main.cpp](main.cpp) | Le chronométrage, la comparaison des résultats, l’affichage et la gestion des erreurs |

```mermaid
flowchart TD
    A["main.cpp · mêmes arguments"]
    B["sortVector()"]
    C["sortDeque()"]
    D["Résultat vector"]
    E["Résultat deque"]
    F["Tailles puis std::equal"]
    G["Affichage du résultat"]
    A --> B
    A --> C
    B --> D
    C --> E
    D --> F
    E --> F
    F -->|si identiques| G
```

Les deux branches représentent deux traitements indépendants, exécutés successivement. Chaque conteneur repart de la suite d’origine.

Les deux versions suivent les mêmes étapes. Pour lire le code une première fois, on peut suivre uniquement la colonne `vector`.

| Étape | Version vector | Version deque |
|---|---|---|
| Lire les arguments et préparer les indices | `sortVector()` | `sortDeque()` |
| Valider chaque entier | `parseNumber()` | `parseNumber()` |
| Former les paires et trier récursivement | `fordJohnsonVector()` | `fordJohnsonDeque()` |
| Choisir le prochain élément à insérer | `vectorOrder()` | `dequeOrder()` |
| Chercher sa position par dichotomie | `findVectorPosition()` | `findDequePosition()` |
| Récupérer les valeurs dans l’ordre trié | `_vector.swap(sorted)` | `_deque.swap(sorted)` |

## Ford-Johnson sur neuf nombres

### 1. Distinguer une valeur, un indice et une position

| Indice d’origine | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| Valeur dans `_vector` | 9 | 3 | 2 | 5 | 8 | 1 | 7 | 4 | 6 |

Au début, `ids` contient les indices de 0 à 8. Pendant le tri, la chaîne `chain` contient elle aussi des indices d’origine. Pour comparer des nombres, il faut donc faire deux lectures.

```cpp
std::size_t id = chain[pos];
int value = _vector[id];
```

```mermaid
flowchart TD
    A["Position 1 dans chain"]
    B["chain[1] = 3"]
    C["Indice initial 3"]
    D["_vector[3] = 5"]
    A --> B
    B --> C
    C --> D
```

Par exemple, quand `chain[1] == 3`, la **position** est 1, l’**indice d’origine** est 3 et la **valeur** est 5. La position du 5 changera au fil des insertions. Son indice d’origine restera 3 jusqu’à la reconstruction finale.

### 2. Comparer les voisins et mémoriser les partenaires

Pour chaque paire, on place l’indice du grand dans `winners`. On garde le lien avec le petit grâce à `partner[big] = small`. Le 6, d’indice 8, est seul.

| Paire en valeurs | Petit, puis grand | Indice ajouté à `winners` | Lien enregistré |
|---|---|---:|---|
| 9 et 3 | (3, 9) | 0 | `partner[0] = 1` |
| 2 et 5 | (2, 5) | 3 | `partner[3] = 2` |
| 8 et 1 | (1, 8) | 4 | `partner[4] = 5` |
| 7 et 4 | (4, 7) | 6 | `partner[6] = 7` |

**Zoom sur la paire 7 et 4.** On conserve deux informations après une seule comparaison.

```mermaid
flowchart TD
    A["7 à l’indice 6 · 4 à l’indice 7"]
    B["4 est plus petit que 7"]
    C["big = 6"]
    D["small = 7"]
    E["Ajouter 6 à winners"]
    F["partner[6] = 7"]
    A --> B
    B --> C
    B --> D
    C --> E
    C --> F
    D --> F
```

Dans `partner[6] = 7`, le 7 à droite du signe égal est **un indice**. En lisant `_vector[7]`, on retrouve la valeur 4.

On sait désormais que 4 est inférieur ou égal à 7. Quand on devra insérer 4, on pourra arrêter la recherche juste avant 7. Cette première comparaison va donc nous servir une deuxième fois.

### 3. Trier récursivement les grands

L’appel récursif reçoit `winners` par référence. Chaque niveau possède sa propre table `partner`. La descente s’arrête quand `ids.size() < 2`. Au retour, chaque niveau réinsère les éléments qu’il avait mis de côté.

Le schéma montre les **valeurs** pour faciliter la lecture. Le code fait circuler leurs indices.

```mermaid
flowchart TD
    A["9 · 3 · 2 · 5 · 8 · 1 · 7 · 4 · 6"]
    B["9 · 5 · 8 · 7"]
    C["9 · 8"]
    D["9 seul"]
    E["8 · 9"]
    F["5 · 7 · 8 · 9"]
    G["1 · 2 · 3 · 4 · 5 · 6 · 7 · 8 · 9"]
    A -->|garder les grands| B
    B -->|garder les grands| C
    C -->|cas de base| D
    D -->|placer 8| E
    E -->|placer 7 puis 5| F
    F -->|placer 2 puis 1 puis 4 puis 6 puis 3| G
```

Quand le tri des quatre grands se termine, `winners` vaut `3 6 4 0`. L’indice 3 désigne le 5. En lisant `partner[3]`, on retrouve l’indice 2, celui du 2. La première paire est donc bien `(2, 5)`.

### 4. Construire la chaîne principale

On numérote les grands **après** leur tri. Chaque `aᵢ` désigne un grand et chaque `bᵢ` son partenaire. Le dernier `b` peut être seul.

| Numéro de paire | 1 | 2 | 3 | 4 | 5 |
|---|---:|---:|---:|---:|---:|
| Grands `aᵢ` | 5 | 7 | 8 | 9 | — |
| Petits ou élément seul `bᵢ` | 2 | 4 | 1 | 3 | 6 |

```mermaid
flowchart TD
    A["Grands triés · 5 7 8 9"]
    B["Partenaires · 2 4 1 3"]
    C["6 seul"]
    D["b₁ vaut 2"]
    E["pending · 2 4 1 3 6"]
    F["chain · 2 5 7 8 9"]
    G["Reste à insérer · 4 1 3 6"]
    A -->|partenaire de 5| D
    B --> E
    C --> E
    D -->|placer en tête| F
    A --> F
    E -->|ignorer b₁| G
```

Ce dessin montre les **valeurs**. Le tableau suivant permet de retrouver les indices réellement stockés.

Comme `b₁ ≤ a₁` et que `a₁` est le plus petit des grands, on place `b₁` devant lui sans comparaison supplémentaire. Le 2 est désormais au début de la chaîne. Le 1, encore en attente, pourra passer devant.

| Variable | Contenu réel | Interprétation |
|---|---|---|
| `winners` | `3 6 4 0` | Indices des grands triés, de valeurs `5 7 8 9` |
| `chain` | `2 3 6 4 0` | Indices de la chaîne principale, de valeurs `2 5 7 8 9` |
| `pending` | `2 7 5 1 8` | Indices des éléments de valeurs `2 4 1 3 6` |
| `partnerPos` | `1 2 3 4` | Positions actuelles des quatre grands dans `chain` |

`b₁` reste dans `pending` pour conserver la numérotation des paires. L’ordre d’insertion commence après lui. Le dernier élément, `6`, n’a aucune entrée dans `partnerPos`.

### 5. Choisir le prochain élément avec Jacobsthal

Le numéro de paire et la valeur à trier sont deux informations différentes. Par exemple, `b₃` signifie « troisième élément de `pending` ». Ici, sa valeur est 1.

```mermaid
flowchart TD
    A["5 éléments dans pending"]
    B["b₁ déjà placé"]
    C["Groupe 2 à 3"]
    D["Groupe 4 à 5"]
    E["b₃ puis b₂"]
    F["b₅ puis b₄"]
    G["Ordre restant · 3 2 5 4"]
    H["Valeurs à insérer · 1 4 6 3"]
    A --> B
    A --> C
    A --> D
    C -->|à rebours| E
    D -->|à rebours| F
    E --> G
    F --> G
    G -->|lire les valeurs| H
```

Les fonctions `vectorOrder()` et `dequeOrder()` produisent des **numéros de b**. La suite de Jacobsthal commence par 0 et 1. Chaque terme vaut le terme précédent plus deux fois celui d’avant. On retient les bornes `1, 3, 5, 11, 21, …`.

On commence avec `previous = 1` et `current = 3`, car `b₁` est déjà placé. On parcourt chaque groupe à l’envers, jusqu’à la borne précédente exclue.

| Bornes | Ordre dans le groupe | Valeurs dans cet exemple |
|---|---|---|
| 1 → 3 | b₃ puis b₂ | 1 puis 4 |
| 3 → 5 | b₅ puis b₄ | 6 puis 3 |

Les deux groupes donnent donc `order = [3, 2, 5, 4]`. Le code convertit ensuite chaque numéro en indice C++ avec `index = order[i] - 1`.

Le calcul `next = current + 2 * previous` donne la borne suivante. Si on avait huit éléments dans `pending`, la borne 11 dépasserait le dernier numéro disponible. Grâce à `std::min(current, count)`, le groupe final serait alors **b₈, b₇, b₆**.

**Calcul des bornes** avec la formule `J(n) = J(n - 1) + 2 × J(n - 2)`.

| previous | current | Calcul de next | Borne suivante |
|---:|---:|---|---:|
| 1 | 3 | 3 + 2 × 1 | 5 |
| 3 | 5 | 5 + 2 × 3 | 11 |
| 5 | 11 | 11 + 2 × 5 | 21 |

Pour suivre la première insertion, il faut passer du numéro de Jacobsthal à la valeur.

| Expression | Résultat | Signification |
|---|---:|---|
| `order[0]` | 3 | Le premier élément à traiter est b₃ |
| `order[0] - 1` | 2 | Position dans `pending`, qui commence à 0 |
| `pending[2]` | 5 | Indice d’origine de b₃ |
| `_vector[5]` | 1 | Valeur à insérer |
| `partnerPos[2]` | 3 | Position actuelle du 8, limite exclue de la recherche |

### 6. Chercher la position et mettre à jour les limites

`findVectorPosition()` et `findDequePosition()` implémentent une recherche binaire qui suit le principe de `std::lower_bound`. On cherche le premier emplacement où la valeur est supérieure ou égale à la cible, ou la fin de la zone si toutes les valeurs sont plus petites.

L’intervalle `[left, right)` inclut `left` et exclut `right`. Pour un élément apparié, `right` est la position actuelle du grand. Pour le 6, sans partenaire, on prend `chain.size()`.

#### Quelle limite utiliser ?

```mermaid
flowchart TD
    A["Élément à insérer"]
    B["Un grand partenaire existe ?"]
    C["b₂ vaut 4 · partenaire 7"]
    D["b₅ vaut 6 · seul"]
    E["right = partnerPos[1]"]
    F["right = chain.size()"]
    G["Chercher dans [0, right)"]
    A --> B
    B -->|oui| C
    B -->|non| D
    C --> E
    D --> F
    E --> G
    F --> G
```

**Pourquoi faut-il mettre à jour `partnerPos` ?** L’insertion du 1 décale tous les grands d’une case. Le partenaire du 4, qui vaut 7, passe alors de la position 2 à la position 3.

| État | Position 0 | Position 1 | Position 2 | Position 3 | Position 4 | Position 5 |
|---|---:|---:|---:|---:|---:|---:|
| Avant d’insérer 1 | 2 | 5 | **7** | 8 | 9 | — |
| Après avoir inséré 1 | 1 | 2 | 5 | **7** | 8 | 9 |

#### Deux tours de boucle pour placer le 4

La valeur 7 fixe la limite. Elle ne fait partie d’aucune des deux comparaisons.

```mermaid
flowchart TD
    A["Zone initiale · 1 2 5"]
    B["mid = 1 · 2 est inférieur à 4"]
    C["Zone restante · 5"]
    D["mid = 2 · 5 est supérieur à 4"]
    E["left = right = 2"]
    A --> B
    B -->|left passe à 2| C
    C --> D
    D -->|right passe à 2| E
```

Pour insérer le 4, on examine donc les valeurs `1 2 5`. Voici les deux tours de recherche.

| Tour | left | right | mid | Valeur lue | Décision |
|---|---:|---:|---:|---:|---|
| 1 | 0 | 3 | 1 | 2 | `2 < 4`, donc `left = mid + 1 = 2` |
| 2 | 2 | 3 | 2 | 5 | `5 ≥ 4`, donc `right = mid = 2` |

Les bornes se rejoignent à la position 2. On y insère **l’indice 7**, qui désigne la valeur 4.

```cpp
chain.insert(chain.begin() + pos, id);
```

#### Que devient la position des grands ?

```mermaid
flowchart TD
    A["Insertion à la position pos"]
    B["Pour chaque grand de position p"]
    C["p est avant pos"]
    D["p est égal ou supérieur à pos"]
    E["Garder p"]
    F["Remplacer p par p + 1"]
    A --> B
    B --> C
    B --> D
    C --> E
    D --> F
```

Après chaque insertion, on incrémente toutes les entrées de `partnerPos` qui vérifient `partnerPos[j] >= pos`. Un grand placé exactement à la position d’insertion est lui aussi décalé.

| Élément | Zone examinée en valeurs | Position trouvée | Chaîne après insertion | `partnerPos` après insertion |
|---|---|---:|---|---|
| b₃ = 1 | 2 5 7 | 0 | **1** 2 5 7 8 9 | `2 3 4 5` |
| b₂ = 4 | 1 2 5 | 2 | 1 2 **4** 5 7 8 9 | `3 4 5 6` |
| b₅ = 6 | 1 2 4 5 7 8 9 | 4 | 1 2 4 5 **6** 7 8 9 | `3 5 6 7` |
| b₄ = 3 | 1 2 4 5 6 7 8 | 2 | 1 2 **3** 4 5 6 7 8 9 | `4 6 7 8` |

**Exemple de lecture de la troisième ligne.** Avant d’insérer le 6 à la position 4, les grands sont aux positions `3 4 5 6`. Le 5 garde sa position 3. Les trois autres grands se décalent, ce qui donne `3 5 6 7`.

### 7. Reconstituer la suite triée

`ids.swap(chain)` transmet les indices triés à l’appelant. Au dernier retour, `sortVector()` ou `sortDeque()` lit les valeurs dans cet ordre, les ajoute à `sorted`, puis échange son contenu avec celui du conteneur d’origine.

```mermaid
flowchart TD
    A["ids commence par 5 2 1"]
    B["_vector[5] vaut 1"]
    C["_vector[2] vaut 2"]
    D["_vector[1] vaut 3"]
    E["sorted commence par 1 2 3"]
    F["Après les neuf lectures · échange avec sorted"]
    A --> B
    A --> C
    A --> D
    B --> E
    C --> E
    D --> E
    E --> F
```

| Indices triés | 5 | 2 | 1 | 7 | 3 | 8 | 6 | 4 | 0 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| Valeurs obtenues | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 |

## Pourquoi b₃ passe-t-il avant b₂ ?

Avec trois éléments, il y a quatre positions d’insertion possibles. Deux comparaisons suffisent pour choisir entre elles. Avec quatre éléments, il y a cinq positions et une troisième comparaison peut être nécessaire.

```mermaid
flowchart TD
    A["Départ · 2 5 7 8 9"]
    B["b₂ avant b₃"]
    C["b₃ avant b₂"]
    D["Zones de 2 puis 4 éléments"]
    E["Zones de 3 puis 3 éléments"]
    F["Au plus 5 comparaisons"]
    G["Au plus 4 comparaisons"]
    A -->|ordre naturel| B
    A -->|Jacobsthal| C
    B --> D
    C --> E
    D --> F
    E --> G
```

| Ordre après b₁ | Première zone | Seconde zone | Maximum pour les deux recherches |
|---|---|---|---:|
| b₂ puis b₃ | 2 5 | 2 4 5 7 | 2 + 3 = 5 |
| b₃ puis b₂ | 2 5 7 | 1 2 5 | 2 + 2 = 4 |

En passant de b₃ à b₂, la chaîne grandit d’un élément, mais le partenaire suivant se trouve plus à gauche. Les deux recherches restent limitées à trois éléments. Les groupes suivants exploitent le même principe avec des limites de 7, 15, 31 éléments, soit `2ᵏ − 1`.

## Comparaisons, coût et chronométrage

Ford-Johnson vise à limiter les **comparaisons entre valeurs**. La trace de cet exemple donne 19 comparaisons par conteneur. Ce décompte exclut les tests sur les indices et la vérification finale avec `std::equal`.

```mermaid
flowchart TD
    A["Paires · 4 + 2 + 1"]
    B["Recherches · 10 + 2"]
    C["7 comparaisons"]
    D["12 comparaisons"]
    E["19 comparaisons par tri"]
    A --> C
    B --> D
    C --> E
    D --> E
```

| Taille de l’appel | Comparaisons des paires | Comparaisons des recherches binaires |
|---|---|---|
| 9 éléments | 4 | 2 + 2 + 3 + 3 = 10 |
| 4 éléments | 2 | 2 |
| 2 éléments | 1 | 0 |
| 1 élément | 0 | 0 |
| **Total** | **7** | **12** |

### Pourquoi le temps peut-il rester élevé ?

- Une recherche binaire dans une zone de taille `m` demande au plus `⌈log₂(m + 1)⌉` comparaisons. Le tri effectue au total `O(n log n)` comparaisons de valeurs.
- Une insertion peut déplacer `O(n)` éléments. De plus, la mise à jour de `partnerPos` parcourt tous les partenaires après chaque insertion. Le temps global de cette implémentation est donc en `O(n²)`.
- Chaque niveau récursif alloue `partner` à la taille du conteneur d’origine. Avec `O(log n)` niveaux simultanés, la mémoire auxiliaire de cette version est en `O(n log n)`.

### Qu’est-ce qui est chronométré ?

La même séquence est mesurée séparément pour chaque conteneur.

```mermaid
flowchart TD
    A["Début de la mesure"]
    B["Conversion des arguments"]
    C["Préparation des indices"]
    D["Tri et reconstruction"]
    E["Fin de la mesure"]
    F["Comparaison et affichage"]
    A --> B
    B --> C
    C --> D
    D --> E
    E -->|après les deux mesures| F
```

Le programme utilise l’horloge monotone POSIX `clock_gettime(CLOCK_MONOTONIC, …)`. Chaque mesure inclut la conversion des arguments, la création des indices, le tri et la reconstruction des valeurs. La vérification avec `std::equal` et l’affichage ont lieu après les deux mesures.

Les temps sont exprimés en microsecondes (`us`). La disposition des données en mémoire et les déplacements peuvent faire varier ces temps, même avec le même nombre de comparaisons. Pour comparer les conteneurs, utiliser plusieurs fois **la même entrée**.

## Détails C++98

<details>
<summary>Conteneurs, itérateurs et fonctions de la STL</summary>

```mermaid
flowchart TD
    A["Deux façons de préparer un vector"]
    B["reserve(4)"]
    C["Créer directement 4 éléments"]
    D["size() vaut 0"]
    E["size() vaut 4"]
    F["Utiliser push_back()"]
    G["Accès possible de 0 à 3"]
    A --> B
    A --> C
    B --> D
    C --> E
    D --> F
    E --> G
```

| Propriété | `std::vector<int>` | `std::deque<int>` |
|---|---|---|
| Organisation en mémoire | Un tableau contigu | Généralement plusieurs blocs |
| Accès par indice `c[i]` | Temps constant | Temps constant |
| Ajout à la fin | Temps constant amorti | Temps constant |
| Insertion au milieu | Peut déplacer les éléments suivants | Peut déplacer les éléments du côté le plus proche |
| Réservation de capacité | `reserve(n)` | Aucune méthode `reserve()` |

Les deux conteneurs permettent de consulter directement l’élément du milieu pendant la recherche binaire. Ils conservent l’ordre dans lequel on place les éléments. C’est Ford-Johnson qui construit l’ordre croissant.

Dans `sortVector()`, `sorted.reserve(ids.size())` réserve de la mémoire avant les `push_back()`. La taille de `sorted` reste nulle. En revanche, `VectorIndices partner(_vector.size())` crée immédiatement les cases nécessaires pour écrire `partner[big] = small`.

**Itérateurs et opérations**

```cpp
chain.insert(chain.begin() + pos, id);
```

```mermaid
flowchart TD
    A["chain · 5 2 3 6 4 0"]
    B["begin() + 2 désigne l’indice 3"]
    C["Insérer 7 juste avant 3"]
    D["chain · 5 2 7 3 6 4 0"]
    E["Valeurs · 1 2 4 5 7 8 9"]
    A --> B
    B --> C
    C --> D
    D --> E
```

Un **itérateur** désigne une position dans un conteneur. `begin()` désigne le premier élément et `end()` la position qui suit le dernier. Les deux conteneurs ont des itérateurs à accès aléatoire, ce qui permet d’écrire `begin() + pos`. Ici, `insert` place `id` avant la position désignée. Si `pos == chain.size()`, l’insertion se fait à la fin.

| Outil utilisé | Rôle dans le programme |
|---|---|
| `clear()`, `size()` | Vider le conteneur avant un nouveau tri et connaître le nombre d’éléments |
| `push_back()`, `back()` | Ajouter un élément à la fin et lire le dernier, notamment celui qui reste seul |
| `std::swap(small, big)` | Échanger deux indices pour orienter une paire |
| `std::min(current, count)` | Limiter le dernier groupe de Jacobsthal aux éléments disponibles |
| `ids.swap(chain)` | Transmettre les indices triés à l’appelant |
| `std::equal(v.begin(), v.end(), d.begin())` | Comparer les résultats élément par élément après avoir vérifié leurs tailles |

Les deux alias d’indices ont la même fonction.

```cpp
typedef std::vector<std::size_t> VectorIndices;
typedef std::deque<std::size_t> DequeIndices;
```

Le paramètre `VectorIndices &ids` autorise la modification du conteneur transmis par l’appelant. Le `const` final de la méthode protège les attributs de l’objet courant. Ces deux propriétés sont compatibles.

</details>

<details>
<summary>Validation des arguments et prévention du dépassement de capacité</summary>

`parseNumber()` convertit les chiffres un par un. Avant de multiplier par 10 et d’ajouter le chiffre suivant, la fonction vérifie que le résultat tiendra dans un `int`.

```cpp
if (number > (INT_MAX - digit) / 10)
    throw std::runtime_error("Error");

number = number * 10 + digit;
```

```mermaid
flowchart TD
    A["Préfixe · 214748364"]
    B["Dernier chiffre 7"]
    C["Dernier chiffre 8"]
    D["2147483647 accepté"]
    E["Error avant le calcul"]
    A --> B
    A --> C
    B --> D
    C --> E
```

Sur un système où `INT_MAX` vaut 2 147 483 647, le préfixe 214 748 364 accepte un dernier chiffre de 0 à 7. Avec 8, le test déclenche l’exception avant la multiplication et l’addition.

</details>

## Tests à reproduire

```mermaid
flowchart TD
    A["Même entrée de test"]
    B["PmergeMe"]
    C["Référence · sort -n"]
    D["vector et deque concordent ?"]
    E["Ligne After"]
    F["Résultat de référence"]
    G["Les deux suites sont identiques ?"]
    A --> B
    A --> C
    B --> D
    B --> E
    C --> F
    E --> G
    F --> G
```

| Commande | Résultat attendu |
|---|---|
| `./PmergeMe 42` | `After: 42` |
| `./PmergeMe 4 3 2 1` | `After: 1 2 3 4` |
| `./PmergeMe 3 5 3 7 5` | `After: 3 3 5 5 7` |
| `./PmergeMe 2147483647 1` | `After: 1 2147483647` avec un `int` de 32 bits |
| `./PmergeMe 2147483648` | `Error` avec un `int` de 32 bits |
| `./PmergeMe 3 1.5` | `Error` |
| `./PmergeMe 0` | `Error` |
| `./PmergeMe -1 2` | `Error` |
| `./PmergeMe` | `Error` |

Sous Linux, cette commande génère 3 000 entiers distincts. Chaque ligne produite par `shuf` devient un argument grâce à `xargs`.

```sh
shuf -i 1-100000 -n 3000 | xargs ./PmergeMe
```

Pour vérifier le résultat indépendamment des deux implémentations, ce test Bash compare la ligne `After:` à un tri numérique de la même entrée. Il suppose que le programme affiche la suite complète sur une ligne.

```bash
(
    set -e
    mapfile -t input < <(shuf -i 1-100000 -n 3000)
    test "${#input[@]}" -eq 3000
    output=$(./PmergeMe "${input[@]}")
    expected=$(printf '%s\n' "${input[@]}" | sort -n | paste -sd ' ' -)
    actual=$(printf '%s\n' "$output" | awk '$1 == "After:" { $1=""; sub(/^ +/, ""); print }')
    if [[ "$actual" == "$expected" ]]; then
        echo "OK — 3 000 entiers vérifiés"
    else
        echo "Échec — vérifier la ligne After: et le tri" >&2
        exit 1
    fi
)
```

`std::equal` permet de vérifier que les deux conteneurs donnent le même résultat. Le test avec `sort -n` permet aussi de détecter une erreur de tri présente dans les deux versions.
