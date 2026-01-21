/**
 * @file cartes.h
 * @brief Système de génération du deck de cartes objectifs.
 */

#pragma once
#include "modele.h"
#include "config.h"

 /**
  * @brief Génère le deck complet des positions possibles via l'algorithme de Heap.
  * @param[in] cfg Configuration contenant les animaux pour la génération.
  * @param[out] nb_cartes_out Pointeur pour récupérer le nombre total de cartes créées.
  * @return Pointeur vers le tableau de positions (deck) alloué dynamiquement.
  */
Position* generer_cartes(Config* cfg, int* nb_cartes_out);

/**
 * @brief Mélange de façon aléatoire le tableau de cartes.
 * @param[in,out] deck Pointeur vers le tableau de positions.
 * @param[in] nb Nombre de cartes à mélanger.
 */
void melanger_cartes(Position* deck, int nb);

/**
 * @brief Libère la mémoire du deck et de toutes les positions associées.
 * @param[in,out] deck Tableau de positions à libérer.
 * @param[in] nb_cartes Nombre total de cartes dans le deck.
 */
void liberer_deck(Position* deck, int nb_cartes);