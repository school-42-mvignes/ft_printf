# ft_printf

Ma réécriture de `printf` en C : une fonction à nombre d'arguments variable qui gère neuf conversions et renvoie le nombre de caractères écrits (projet de l'école 42).
Elle se compile en une bibliothèque statique, `libftprintf.a`.

![printf et ft_printf côte à côte](assets/test_main.gif)

## Sommaire

- [Fonctionnalités](#fonctionnalités)
- [Installation](#installation)
- [Utilisation](#utilisation)
- [Conversions](#conversions)
- [Démonstration : mon programme de test](#démonstration--mon-programme-de-test)
- [Fonctionnement](#fonctionnement)
- [Deux bugs trouvés après coup, et corrigés](#deux-bugs-trouvés-après-coup-et-corrigés)
- [Défauts connus et leur cause](#défauts-connus-et-leur-cause)
- [Structure du projet](#structure-du-projet)

## Fonctionnalités

- `int ft_printf(const char *format, ...)`, même prototype que `printf`.
- Neuf conversions : `%c` `%s` `%p` `%d` `%i` `%u` `%x` `%X` `%%`.
- Même valeur de retour que `printf` : le nombre de caractères écrits.
- `(null)` pour une chaîne nulle et `(nil)` pour un pointeur nul, comme la glibc.
- Aucune allocation : pas de `malloc`, donc pas de fuite possible.

## Installation

Il faut un compilateur C (`cc`, gcc ou clang) et `make`. Testé sous Linux, sur x86-64 et ARM64.

```sh
git clone https://github.com/school-42-mvignes/ft_printf.git
cd ft_printf
make
```

| Règle | Effet |
|---|---|
| `make` / `make all` | compile `libftprintf.a` |
| `make clean` | supprime les `.o` |
| `make fclean` | supprime les `.o` et `libftprintf.a` |
| `make re` | `fclean` puis `all` |

## Utilisation

```c
#include "ft_printf.h"

int	main(void)
{
	int	n;

	n = ft_printf("100%% %c %s %d %x\n", 'z', "mix", -5, 48879);
	ft_printf("%d caracteres ecrits\n", n);
	return (0);
}
```

```sh
cc main.c libftprintf.a -o programme
```

```
100% z mix -5 beef
19 caracteres ecrits
```

## Conversions

| Conversion | Argument | Exemple | Sortie |
|---|---|---|---|
| `%c` | un caractère | `ft_printf("%c", 'a')` | `a` |
| `%s` | une chaîne | `ft_printf("%s", "hello")` | `hello` |
| `%p` | une adresse | `ft_printf("%p", ptr)` | `0x7ffe1234abcd` |
| `%d` `%i` | un entier signé | `ft_printf("%d", -2147483648)` | `-2147483648` |
| `%u` | un entier non signé | `ft_printf("%u", -42)` | `4294967254` |
| `%x` `%X` | un entier en hexadécimal | `ft_printf("%x %X", 255, 255)` | `ff FF` |
| `%%` | aucun | `ft_printf("100%%")` | `100%` |

Les drapeaux et largeurs de champ (`%-5d`, `%05d`, `%#x`, `%+d`…) ne sont pas gérés : je n'ai pas fait la partie bonus.

## Démonstration : mon programme de test

Pendant le projet, j'ai écrit un petit programme interactif pour comparer ma fonction à l'originale. Il est resté en commentaire à la fin de `ft_printf.c`. On choisit une conversion dans un menu, puis il affiche la sortie et la valeur de retour de `printf` (en vert) et de `ft_printf` (en magenta) avec les mêmes arguments, y compris des cas limites : `INT_MAX`, des négatifs passés à `%u` et `%x`, `LONG_MAX` et `LONG_MIN` comme adresses.

Dans la vidéo en haut de page, les choix 4 (`%d`), 7 (`%x`) et 3 (`%p`) donnent des sorties et des `RESULT` identiques.

Pour le relancer, il suffit de retirer le `/*` et le `*/` qui entourent ce `main`, ou de le copier dans un fichier à part :

```sh
make
cc main.c libftprintf.a -o test_printf
./test_printf
```

## Fonctionnement

- **`ft_printf`** parcourt la chaîne de format. Un caractère ordinaire est écrit tel quel ; après un `%`, le caractère suivant est passé à `ft_condition`.
- **`ft_condition`** lit le bon type d'argument avec `va_arg` et appelle la fonction d'affichage correspondante.
- **Une seule fonction pour tous les nombres** : `ft_putnbr_printf(long long nb, char *base)`. La base est donnée sous forme de chaîne, `"0123456789"` ou `"0123456789abcdef"`, et sa longueur sert de diviseur. `%d`, `%i`, `%u`, `%x` et `%X` passent tous par elle. Le `long long` permet de traiter `-2147483648` et les `unsigned int` sans cas particulier.
- **Chaque fonction d'affichage renvoie le nombre de caractères écrits**, et `ft_printf` additionne ces retours pour sa propre valeur de retour.

Ma première version avait une fonction par type (décimal signé, non signé, hexadécimal). Je les ai ensuite réunies en une seule, puisqu'elles ne diffèrent que par la base : c'est la dernière étape de l'historique des commits.

## Deux bugs trouvés après coup, et corrigés

J'ai rendu ce projet en novembre 2025 et il a été validé. En reprenant le dépôt un an plus tard, j'ai trouvé deux bugs que ni mes tests ni la correction de l'école n'avaient montrés, parce qu'ils n'apparaissent pas sur les postes de l'école. Ils sont corrigés dans les deux derniers commits de code.

### La fonction ne marchait que sur x86-64

Sur une machine ARM64 (un Mac Apple Silicon, par exemple), chaque conversion réaffichait le premier argument, puis le programme finissait par planter :

```
ft_printf("%d %d %d %d", 0, -1, 2147483647, -2147483648);
x86-64 :  0 -1 2147483647 -2147483648
ARM64  :  0 0 0 0
```

Un `va_list` est un marque-page dans la liste des arguments : chaque `va_arg` lit un argument et avance d'un cran. `ft_printf` passait ce marque-page **par valeur** à `ft_condition`, qui y lisait l'argument. D'après la norme C, le `va_list` de l'appelant est alors dans un état indéterminé.

- Sur x86-64, `va_list` est un tableau : c'est son adresse qui est transmise, donc le vrai marque-page avance. Le code marchait, mais par chance.
- Sur ARM64, c'est une copie qui est transmise : le marque-page de `ft_printf` ne bougeait jamais.

Correction : passer un pointeur.

```c
int	ft_condition(char formati, va_list *args);     /* était : va_list args */
calcul += ft_putnbr_printf(va_arg(*args, int), "0123456789");
total += ft_condition(format[i + 1], &args);
```

### Le Makefile ne passait pas avec gcc

La règle de compilation contenait `-I ft_printf.h` : l'option `-I` attend un dossier, pas un fichier. clang l'ignore, mais gcc le signale, et avec `-Werror` la compilation s'arrêtait (`ft_printf.h: not a directory`). gcc refusait aussi un test `nb < 0` sur un `unsigned long`, jamais vrai. L'option et le test sont retirés.

Après ces deux corrections, la bibliothèque compile avec gcc et clang, et donne les mêmes sorties et valeurs de retour que `printf` sur x86-64 comme sur ARM64.

## Défauts connus et leur cause

### Un appel système par caractère

Chaque caractère est écrit par son propre `write`. Le vrai `printf` remplit un tampon et l'envoie en une fois.

Mesure sur 200 000 lignes (8,4 Mo) redirigées vers un fichier, dans un conteneur x86-64 émulé (les temps absolus sont donc gonflés, c'est l'écart qui compte) :

| | Appels à `write` | Temps |
|---|---|---|
| `printf` | 2 056 | 0,03 s |
| `ft_printf` | 8 418 986 | 1,91 s |

*Correction : écrire dans un tampon et ne faire qu'un `write` quand il est plein et à la fin de l'appel.*

### Autres points

- **Un `%` en dernier caractère** fait lire un octet après la fin de la chaîne de format : l'indice avance de deux et saute le `'\0'`.
- **Une conversion inconnue est avalée** sans rien afficher : `ft_printf("[%z]")` écrit `[]`, et `%-5d` écrit `5d`.
- **Les erreurs de `write` ne sont pas gérées.** Si la sortie standard est fermée, `ft_printf("abc %d", 42)` renvoie `-2` au lieu de `-1`.
- **Du code inutilisé est resté** : `ft_strlenint` n'est appelée nulle part, et une ancienne fonction est en commentaire à la fin de `ft_print_int.c`.

## Structure du projet

```
Makefile           règles all, clean, fclean, re
ft_printf.h        prototypes
ft_printf.c        ft_printf, ft_condition, et mon programme de test en commentaire
ft_print_char.c    affichage d'un caractère et d'une chaîne
ft_print_int.c     affichage des nombres dans une base, et des adresses
ft_size.c          ft_strlen
assets/            GIF de ce README
```

## Auteur

Matthieu Vignes (`mvignes`) — École 42 Paris.
