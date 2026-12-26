# CPP07 - Guide des notions du module

![C++98](https://img.shields.io/badge/C%2B%2B-98-blue.svg)
![Module](https://img.shields.io/badge/42-CPP07-black.svg)
![Notions](https://img.shields.io/badge/notions-templates%20%7C%20r%C3%A9f%C3%A9rences%20%7C%20copie%20profonde-purple.svg)

Comment échanger deux entiers puis deux chaînes de caractères avec une seule fonction ? CPP07 part de cette question pour construire progressivement une classe de tableau utilisable avec plusieurs types.

> [!NOTE]
> Un template décrit une famille de fonctions ou de classes. Quand le compilateur rencontre `Array<int>`, il utilise le modèle `Array<T>` avec `T = int`. Cette étape s’appelle l’instanciation.

## Sommaire

| Exercice | Notion | Ce que tu peux vérifier |
|---|---|---|
| [ex00](#1-swap-min-et-max) | Fonctions templates | Quel objet est renvoyé en cas d’égalité ? |
| [ex01](#2-iter) | Fonction passée en argument | Pourquoi `increment` modifie-t-elle le tableau ? |
| [ex02](#3-array) | Classe template | Pourquoi une copie peut-elle changer sans toucher à l’original ? |
| [Mémo](#mémo-pour-lévaluation) | Révision | Comment expliquer les deux exceptions du test ? |

## Compilation et utilisation

Depuis `Module07/`, chaque exercice utilise son propre Makefile avec `-Wall -Wextra -Werror -std=c++98`.

```bash
(cd ex00 && make && ./whatever)
(cd ex01 && make && ./iter)
(cd ex02 && make && ./array)
```

Pour reconstruire l’exercice du tableau, lance `make -C ex02 re`. La commande `make -C ex02 fclean` supprime les objets et l’exécutable.

---

## 1. swap, min et max

Dans [whatever.hpp](ex00/whatever.hpp), `typename T` introduit un paramètre de type. Le compilateur déduit `T` à partir des arguments de l’appel.

```cpp
template <typename T>
void swap(T &a, T &b)
{
    T tmp = a;
    a = b;
    b = tmp;
}
```

```text
::swap(a, b)  avec deux int           → T = int
::swap(c, d)  avec deux std::string   → T = std::string
```

Les références `T &` permettent à la fonction de modifier les objets de l’appelant. Avec les valeurs du [main](ex00/main.cpp), l’échange se déroule ainsi.

| Moment | `a` | `b` | `tmp` |
|---|---:|---:|---:|
| Entrée | 2 | 3 | — |
| `T tmp = a` | 2 | 3 | 2 |
| `a = b` | 3 | 3 | 2 |
| `b = tmp` | 3 | 2 | 2 |

Le préfixe `::` sélectionne la fonction définie dans l’espace global. C’est utile avec `std::string`, car une recherche de fonction sans qualification pourrait aussi trouver des fonctions de `std`.

### Que se passe-t-il à égalité ?

```cpp
template <typename T>
const T &min(const T &a, const T &b)
{
    if (a < b)
        return a;
    return b;
}
```

La comparaison est stricte. Quand `a == b`, on retourne `b`. La version `max` utilise `>` et fait le même choix à égalité.

Pourquoi comparer les adresses dans le test ? Deux objets peuvent contenir la même valeur. Vérifier `&minimum == &b` prouve que le résultat désigne le deuxième objet.

> [!TIP]
> Le type choisi doit fournir les opérations utilisées dans le corps du template. Ici, `swap` demande une copie et des affectations, `min` utilise `<` et `max` utilise `>`. Un appel comme `::min(2, 3.5)` propose deux types différents pour le même `T`. Avec `::min<double>(2, 3.5)`, le choix devient explicite.

---

## 2. iter

[iter.hpp](ex01/iter.hpp) sépare le parcours du tableau de l’action à appliquer à chaque élément.

```cpp
template <typename T, typename F>
void iter(T *array, const std::size_t length, F f)
{
    for (std::size_t i = 0; i < length; i++)
        f(array[i]);
}
```

| Paramètre | Rôle |
|---|---|
| `T` | Type de l’élément, éventuellement qualifié par `const` |
| `array` | Pointeur vers le premier élément |
| `length` | Nombre d’éléments que l’appelant autorise à parcourir |
| `F` | Type de l’action passée à la fonction |
| `f(array[i])` | Appel de cette action sur l’élément courant |

Le pointeur reçu ne porte aucune information sur la longueur du tableau. Pour quatre cases, l’appelant doit donc transmettre `4`. Une longueur excessive provoquerait un accès hors limites.

### Lire ou modifier ?

Dans [le main](ex01/main.cpp), `print<int>` sélectionne la version de `print` qui lit un entier par référence constante. `increment` reçoit une référence modifiable.

```cpp
int tab[] = {1, 2, 3, 4};
iter(tab, 4, print<int>);
iter(tab, 4, increment);
```

```text
Avant      [1] [2] [3] [4]
            ↓   ↓   ↓   ↓     increment(int &val)
Après      [2] [3] [4] [5]
```

Si `increment` recevait un `int` par valeur, elle modifierait une copie locale. Avec `int &`, chaque appel modifie directement une case de `tab`.

Le même parcours fonctionne sur `const int numbers[]` avec `print<int>`. Dans cet appel, `T` vaut `const int`. Le compilateur empêcherait d’envoyer ces éléments à `increment(int &)`.

---

## 3. Array

[Array.hpp](ex02/Array.hpp) déclare `Array<T>` et inclut [Array.tpp](ex02/Array.tpp) à la fin. Le compilateur voit ainsi les définitions quand il instancie le template. Le fichier `.tpp` permet de séparer visuellement la déclaration de l’implémentation.

### Construction et accès

```cpp
Array<int> numbers(3);
numbers[1] = 42;
const Array<int> &view = numbers;
std::cout << view[1] << std::endl;
```

```text
numbers    _size = 3
           _data ───► [0] [42] [0]
                        0    1   2
```

Le constructeur vide fixe `_data` à `0` et `_size` à `0`. Pour une taille positive, `new T[n]()` initialise les éléments par valeur. Avec `int`, les cases valent zéro. Le destructeur libère le tableau avec `delete[]`.

| Surcharge | Utilisation |
|---|---|
| `T &operator[](std::size_t index)` | Permet de lire ou d’écrire via `numbers[1]` |
| `const T &operator[](std::size_t index) const` | Permet de lire via `view[1]` et interdit l’écriture |

### Trois objets et trois zones mémoire

```cpp
Array<int> copy(numbers);
Array<int> assigned;
assigned = numbers;
copy[0] = -1;
assigned[0] = -2;
```

```text
numbers  ──► [ 0] [42] [0]    original
copy     ──► [-1] [42] [0]    constructeur de copie
assigned ──► [-2] [42] [0]    opérateur d’affectation
```

Le constructeur de copie alloue un nouveau tableau et copie chaque élément. Si une affectation d’élément lance une exception, le bloc `catch (...)` libère le nouveau tableau, puis `throw;` propage l’erreur.

L’opérateur `=` commence par construire une copie temporaire. Il échange ensuite les pointeurs et les tailles. L’ancien tableau est libéré à la destruction du temporaire. Si la construction de la copie échoue, l’objet de destination conserve son état.

### Pourquoi le programme affiche-t-il deux exceptions ?

[Le test](ex02/main.cpp) remplit 750 cases et garde un tableau témoin `mirror`. Il vérifie que les copies ont les mêmes valeurs, modifie leurs premières cases, détruit les copies et contrôle de nouveau les 750 valeurs de l’original.

```text
Valid indices: 0 to 749
numbers[-2] -> Index out of bounds (expected)
numbers[750] -> Index out of bounds (expected)
After exceptions: numbers[0] = 42
```

Le paramètre de `operator[]` est un `std::size_t`, un type non signé. La conversion de `-2` donne une très grande valeur. Les deux appels vérifient donc `index >= _size`. Chaque exception est interceptée séparément et le tableau reste utilisable.

## Mémo pour l’évaluation

| Question | Réponse courte |
|---|---|
| Quand le type du template est-il choisi ? | À la compilation |
| À quoi sert `F` dans `iter` ? | À accepter plusieurs actions avec le même parcours |
| Pourquoi `const T &` dans `min` ? | Pour désigner un opérande en lecture seule et éviter une copie |
| Comment prouver la copie profonde ? | Modifier les copies puis vérifier l’original après leur destruction |
| Quel est le dernier indice valide ? | `size() - 1` pour un tableau non vide |
