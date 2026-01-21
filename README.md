# Projet Crazy Circus

Bienvenue dans le dépôt du projet **Crazy Circus**. Ce programme est une adaptation numérique en langage C du jeu de société créé par Dominique Ehrhard. Il permet de simuler une partie complète en ligne de commande, incluant la gestion des piles d'animaux, la génération d'objectifs et le calcul des scores.

## Présentation

Le jeu met au défi les joueurs de trouver la séquence d'ordres la plus rapide pour déplacer des animaux (Lion, Ours, Éléphant, etc.) d'une configuration initiale vers une configuration cible.

Le programme gère :

- La manipulation dynamique des piles (podiums).
- La validation stricte des ordres de déplacement.
- La génération aléatoire et exhaustive des cartes objectifs (via l'algorithme de Heap).
- Le suivi des scores et l'élimination des joueurs en cas d'erreur.

### Règles officielles

Les règles complètes du jeu original, incluant la signification précise des ordres, sont consultables à cette adresse :
[http://crazycircus.free.fr/goodies/regles_crazy_circus.pdf](http://crazycircus.free.fr/goodies/regles_crazy_circus.pdf)

## Architecture du Code

Le projet est conçu de manière modulaire :

| Fichier              | Description                                                       |
| :------------------- | :---------------------------------------------------------------- |
| **`main.c`**         | Point d'entrée. Orchestre la boucle de jeu et les tours.          |
| **`modele.c/.h`**    | Cœur du jeu. Définit les structures et la logique des mouvements. |
| **`affichage.c/.h`** | Gère l'interface console et le formatage visuel des piles.        |
| **`joueur.c/.h`**    | Gère les participants, leurs scores et leurs statuts.             |
| **`cartes.c/.h`**    | Génère le deck des positions et mélange les cartes.               |
| **`config.c/.h`**    | Charge et valide les paramètres du fichier `.cfg`.                |

## Installation et Compilation

### Prérequis

- Un compilateur C (GCC recommandé).
- Un environnement terminal (Windows, Linux ou macOS).

### Compilation

Pour compiler le projet, ouvrez un terminal dans le dossier contenant les sources et exécutez la commande suivante :

```bash
gcc -o crazy_circus main.c modele.c joueur.c config.c cartes.c affichage.c -Wall -Wextra
```

Cela générera un exécutable nommé `crazy_circus` (ou `crazy_circus.exe` sur Windows).

## Utilisation

### Lancement de la partie

Le programme nécessite les noms des joueurs en arguments lors du lancement. Il faut au minimum **2 joueurs** avec des noms **distincts**.

**Syntaxe :**

```bash
crazy_circus.exe [Joueur1] [Joueur2] ...

```

**Exemple :**

```bash
crazy_circus.exe Alice Bob Charlie

```

### Déroulement d'un tour

1. **Duel Visuel :** Le programme affiche deux configurations :

- À gauche : La position actuelle des animaux.
- À droite : La position objectif à atteindre.

2. **Proposition d'un joueur :**
   Lorsqu'un joueur a trouvé la solution, il doit taper son **nom** suivi de la **séquence d'ordres** (sans espace entre les ordres).

- _Exemple :_ `Alice KIMALONI`

3. **Validation :**

- ✅ **Succès :** Si la séquence mène à la configuration cible, le joueur gagne un point et une nouvelle manche commence.
- ❌ **Échec :** Si la séquence est incorrecte ou impossible, le joueur est **éliminé** pour le reste du tour. Les autres joueurs peuvent continuer à chercher.
- 🏆 **Victoire par forfait :** S'il ne reste qu'un seul joueur en lice, il remporte automatiquement le point.

## 🔧 Configuration (`crazy.cfg`)

Le comportement du jeu est entièrement paramétrable via le fichier `crazy.cfg` qui doit se trouver dans le même répertoire que l'exécutable.

### Règles de formatage

Le fichier doit contenir exactement deux lignes :

1. **Ligne 1 :** La liste des noms d'animaux (séparés par des espaces). Il en faut au minimum **2**.
2. **Ligne 2 :** La liste des ordres autorisés (séparés par des espaces). Il en faut au minimum **3**.

Les ordres doivent être choisis parmi la liste officielle : `KI`, `LO`, `SO`, `NI`, `MA`.

### Exemple de fichier `crazy.cfg` valide

```text
OURS ELEPHANT LION
KI LO SO NI MA

```

> **Attention :** Si le fichier est absent, mal formaté, ou contient des ordres inconnus, le programme affichera un message d'erreur explicite et s'arrêtera immédiatement par sécurité. Il doit contenir au minimum 3 ordres et au maximum 5 ordres. Il faut au moins 2 animaux.
