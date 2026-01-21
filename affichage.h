/**
 * @file affichage.h
 * @brief Utilitaires d'affichage console pour l'interface de jeu.
 */

#pragma once
#include "modele.h"
#include "config.h"

 /**
  * @brief Détermine la largeur de colonne nécessaire pour une pile d'animaux.
  * @param[in] p Pointeur vers la pile.
  * @param[in] animaux Tableau des définitions d'animaux.
  * @param[in] min_largeur Largeur minimale par défaut.
  * @return La largeur maximale trouvée (nom le plus long ou min_largeur).
  */
int calculer_largeur_pile(Pile* p, Animal* animaux, int min_largeur);

/**
 * @brief Affiche la situation actuelle face à l'objectif.
 * @param[in] depart Position courante sur le plateau.
 * @param[in] arrivee Position cible à atteindre.
 * @param[in] animaux Tableau des animaux pour l'affichage des noms.
 * @param[in] nb_animaux Nombre total d'animaux.
 */
void afficher(Position* depart, Position* arrivee, Animal* animaux, int nb_animaux);

/**
 * @brief Affiche l'aide des commandes disponibles selon la configuration.
 * @param[in] cfg Pointeur vers la configuration chargée.
 */
void afficher_commandes_autorisees(Config* cfg);