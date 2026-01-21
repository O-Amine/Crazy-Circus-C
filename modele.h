/**
 * @file modele.h
 * @brief Déclarations des structures et prototypes pour la manipulation des piles d'animaux.
 */

#pragma once

 /**
  * @brief Représente un animal avec son nom et son identifiant.
  */
typedef struct {
    char* nom; ///< Pointeur vers le nom de l'animal alloué dynamiquement.
    int id;    ///< Identifiant numérique unique de l'animal.
} Animal;

/**
 * @brief Structure de données gérant une pile d'identifiants d'animaux.
 */
typedef struct {
    int* animaux_ids; ///< Tableau dynamique contenant les IDs des animaux. 
    int nb;           ///< Nombre actuel d'animaux dans la pile.
    int capacite;     ///< Capacité totale de stockage allouée pour la pile.
} Pile;

/**
 * @brief Représente l'état des deux podiums (piles) du cirque.
 */
typedef struct {
    Pile bleu;  ///< Podium bleu.
    Pile rouge; ///< Podium rouge.
} Position;

/**
 * @brief Initialise une position avec une capacité basée sur le nombre total d'animaux.
 * @param[out] p Pointeur vers la position à initialiser.
 * @param[in] nb_animaux_total Nombre d'animaux pour définir la capacité des piles.
 */
void init_position(Position* p, int nb_animaux_total);

/**
 * @brief Libère la mémoire allouée pour les piles d'une position.
 * @param[in,out] p Pointeur vers la position à libérer.
 */
void liberer_position(Position* p);

/**
 * @brief Effectue une copie profonde d'une position source vers une destination.
 * @param[out] dest Pointeur vers la position de destination.
 * @param[in] src Pointeur vers la position source à copier.
 * @param[in] nb_animaux_total Nombre total d'animaux pour le transfert des données.
 */
void copier_position(Position* dest, Position* src, int nb_animaux_total);

/**
 * @brief Ajoute un animal au sommet d'une pile.
 * @param[in,out] p Pointeur vers la pile.
 * @param[in] id Identifiant de l'animal à ajouter.
 */
void empiler(Pile* p, int id);

/**
 * @brief Retire l'animal au sommet d'une pile.
 * @param[in,out] p Pointeur vers la pile.
 * @return L'identifiant de l'animal retiré, ou -1 si la pile est vide.
 */
int depiler(Pile* p);

/**
 * @brief Compare deux positions pour vérifier si elles sont identiques.
 * @param[in] p1 Première position.
 * @param[in] p2 Seconde position.
 * @return 1 si les positions sont identiques, 0 sinon.
 */
int sont_identiques(Position p1, Position p2);

/**
 * @brief Exécute un ordre de mouvement sur une position donnée.
 * @param[in,out] p Pointeur vers la position à modifier.
 * @param[in] ordre Chaîne de caractères représentant l'ordre (ex: "KI", "LO", "SO").
 * @return 1 si l'ordre est exécuté avec succès, 0 en cas d'impossibilité.
 */
int executer_ordre(Position* p, char* ordre);