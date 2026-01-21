/**
 * @file main.c
 * @brief Fonction principal du projet.
 */
#pragma warning (disable : 4996 6001 6011 6031 6054 6308 28182)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "modele.h"
#include "joueur.h"
#include "config.h"
#include "cartes.h"
#include "affichage.h"
/**
 * @brief Vérifie si une chaîne correspond à un ordre autorisé dans la configuration.
 * @param[in] ordre Chaîne de caractères de l'ordre (ex: "KI").
 * @param[in] cfg Pointeur vers la configuration.
 * @return 1 si l'ordre est valide, 0 sinon.
 */
int est_ordre_autorise(char* ordre, Config* cfg) {
    for (int i = 0; i < cfg->nb_ordres; i++) {
        if (strncmp(ordre, cfg->ordres_dispos[i], 2) == 0) return 1;
    }
    return 0;
}

int main(int argc, char* argv[]) {
    setvbuf(stdout, NULL, _IONBF, 0);

    if (argc < 3) {
        printf("Usage: %s [Joueur1] [Joueur2] ...\n", argv[0]);
        return 1;
    }

    for (int i = 1; i < argc; i++) {
        for (int j = i + 1; j < argc; j++) {
            if (strcmp(argv[i], argv[j]) == 0) {
                printf("Erreur : Les noms des joueurs doivent etre distincts.\n");
                printf("Doublon detecte : '%s'\n", argv[i]);
                return 1;
            }
        }
    }

    int nb_joueurs = argc - 1;
    Joueur* joueurs = initialiser_joueurs(nb_joueurs, argv);

    Config cfg;
    if (!charger_config("crazy.cfg", &cfg)) {
        printf("Erreur: Impossible de lire crazy.cfg\n");
        return 1;
    }

    int nb_cartes = 0;
    Position* deck = generer_cartes(&cfg, &nb_cartes);
    melanger_cartes(deck, nb_cartes);

    afficher_commandes_autorisees(&cfg);

    Position actuelle;
    init_position(&actuelle, cfg.nb_animaux);
    copier_position(&actuelle, &deck[0], cfg.nb_animaux);

    int idx_carte = 1;

    while (idx_carte < nb_cartes) {
        Position objectif = deck[idx_carte];

        afficher(&actuelle, &objectif, cfg.animaux, cfg.nb_animaux);

        int tour_gagne = 0;
        int joueurs_en_lice = nb_joueurs;

        while (!tour_gagne && joueurs_en_lice > 0) {
            char nom[256];
            char sequence[1024];

            scanf("%s %s", nom, sequence);

            int j_idx = trouver_joueur(joueurs, nb_joueurs, nom);

            if (j_idx == -1) {
                printf("Joueur inconnu-- %s ne fait pas partie de la partie\n", nom);
                continue;
            }

            if (joueurs[j_idx].statut == ELIMINE) {
                printf("%s ne peut pas jouer ce tour\n", nom);
                continue;
            }

            int syntaxe_ok = 1;
            int len = (int)strlen(sequence);
            if (len % 2 != 0) syntaxe_ok = 0;
            else {
                for (int i = 0; i < len; i += 2) {
                    if (!est_ordre_autorise(&sequence[i], &cfg)) {
                        syntaxe_ok = 0; break;
                    }
                }
            }

            if (!syntaxe_ok) {
                printf("Un ordre n'existe pas-- %s peut rejouer\n", nom);
                continue;
            }

            Position test;
            init_position(&test, cfg.nb_animaux);
            copier_position(&test, &actuelle, cfg.nb_animaux);

            int execution_possible = 1;
            for (int i = 0; i < len; i += 2) {
                if (!executer_ordre(&test, &sequence[i])) {
                    execution_possible = 0; break;
                }
            }

            if (execution_possible && sont_identiques(test, objectif)) {
                printf("%s gagne un point\n\n", nom);
                joueurs[j_idx].score++;

                copier_position(&actuelle, &objectif, cfg.nb_animaux);
                idx_carte++;
                tour_gagne = 1;
                reset_statut_tour(joueurs, nb_joueurs);
            }
            else {
                printf("La sequence ne conduit pas a la situation attendue-- %s ne peut plus jouer durant ce tour\n", nom);
                joueurs[j_idx].statut = ELIMINE;
                joueurs_en_lice--;

                if (joueurs_en_lice == 1 && nb_joueurs > 1) {
                    for (int k = 0; k < nb_joueurs; k++) {
                        if (joueurs[k].statut == EN_LICE) {
                            printf("%s gagne un point car c'est le dernier joueur en lice !\n\n", joueurs[k].nom);
                            joueurs[k].score++;

                            copier_position(&actuelle, &objectif, cfg.nb_animaux);
                            idx_carte++;
                            tour_gagne = 1;
                            reset_statut_tour(joueurs, nb_joueurs);
                            break;
                        }
                    }
                }
            }
            liberer_position(&test);
        }

        if (!tour_gagne) {
            printf("Personne n'a trouve. Carte suivante.\n\n");
            copier_position(&actuelle, &objectif, cfg.nb_animaux);
            idx_carte++;
            reset_statut_tour(joueurs, nb_joueurs);
        }
    }

    afficher_classement(joueurs, nb_joueurs);

    liberer_position(&actuelle);
    liberer_deck(deck, nb_cartes);
    liberer_config(&cfg);
    liberer_joueurs(joueurs, nb_joueurs);

    return 0;
}