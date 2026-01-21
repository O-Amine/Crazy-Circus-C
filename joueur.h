/**
 * @file joueur.h
 * @brief Gestion des structures joueurs et du système de points.
 */

#pragma once

enum {
    /**
    * @brief TAILLE_BUFFER Taille standard pour la lecture des entrées.
    */
    TAILLE_BUFFER = 256
};

typedef enum {
    /***
    @brief StatutTour État d'activité d'un joueur pendant un tour.
    */
    EN_LICE, ///< Le joueur peut encore participer au tour.
    ELIMINE  ///< Le joueur est disqualifié pour le tour actuel.
} StatutTour;

/**
 * @brief Structure contenant les informations d'un participant.
 */
typedef struct {
    char* nom;         ///< Nom du joueur alloué dynamiquement.
    int score;         ///< Score cumulé du joueur.
    StatutTour statut; ///< Statut actuel du joueur dans le tour. 
} Joueur;

/**
 * @brief Alloue et initialise le tableau de joueurs.
 * @param[in] nb_joueurs Nombre de joueurs à créer.
 * @param[in] argv Tableau des arguments de la ligne de commande contenant les noms.
 * @return Pointeur vers le tableau de joueurs alloué.
 */
Joueur* initialiser_joueurs(int nb_joueurs, char** argv);

/**
 * @brief Libère la mémoire associée au tableau de joueurs.
 * @param[in,out] joueurs Tableau de joueurs à libérer.
 * @param[in] nb_joueurs Nombre de joueurs dans le tableau.
 */
void liberer_joueurs(Joueur* joueurs, int nb_joueurs);

/**
 * @brief Réinitialise le statut de tous les joueurs pour un nouveau tour.
 * @param[in,out] joueurs Tableau de joueurs.
 * @param[in] nb_joueurs Nombre de joueurs.
 */
void reset_statut_tour(Joueur* joueurs, int nb_joueurs);

/**
 * @brief Affiche le classement final des joueurs par score décroissant.
 * @param[in] joueurs Tableau de joueurs.
 * @param[in] nb_joueurs Nombre de joueurs.
 */
void afficher_classement(Joueur* joueurs, int nb_joueurs);

/**
 * @brief Recherche un joueur dans le tableau à partir de son nom.
 * @param[in] joueurs Tableau de joueurs.
 * @param[in] nb Nombre total de joueurs.
 * @param[in] nom Chaîne de caractères du nom recherché.
 * @return L'index du joueur trouvé, ou -1 sinon.
 */
int trouver_joueur(Joueur* joueurs, int nb, char* nom);