/**
 * @file config.h
 * @brief Déclarations des fonctions de chargement de la configuration du cirque.
 */

#pragma once
#include "modele.h"

 /**
  * @brief Structure stockant les paramètres globaux chargés.
  */
typedef struct {
    Animal* animaux;      ///< Tableau dynamique des animaux du cirque.
    int nb_animaux;       ///< Nombre total d'animaux chargés.
    char** ordres_dispos; ///< Liste des ordres autorisés lus dans le fichier.
    int nb_ordres;        ///< Nombre d'ordres disponibles.
} Config;

/**
 * @brief Lit le fichier de configuration pour remplir la structure Config.
 * @param[in] nom_fichier Chemin du fichier (ex: "crazy.cfg").
 * @param[out] cfg Pointeur vers la structure de destination.
 * @return 1 si le chargement a réussi, 0 sinon.
 */
int charger_config(const char* nom_fichier, Config* cfg);

/**
 * @brief Libère la mémoire allouée lors du chargement de la configuration.
 * @param[in,out] cfg Pointeur vers la configuration à libérer.
 */
void liberer_config(Config* cfg);