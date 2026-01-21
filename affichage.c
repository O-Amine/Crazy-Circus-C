/**
 * @file affichage.c
 * @brief Définitions des fonctions pour l'affichage console de l'interface de jeu.
 */
#pragma warning (disable : 4996 6001 6011 6031 6054 6308 28182)
#include <stdio.h>
#include <string.h>
#include "affichage.h"

int calculer_largeur_pile(Pile* p, Animal* animaux, int min_largeur) {
    int max_l = min_largeur;
    for (int i = 0; i < p->nb; i++) {
        int len = (int)strlen(animaux[p->animaux_ids[i]].nom);
        if (len > max_l) max_l = len;
    }
    return max_l;
}

void afficher(Position* depart, Position* arrivee, Animal* animaux, int nb_animaux) {
    int w_bg = calculer_largeur_pile(&depart->bleu, animaux, 4);
    int w_rg = calculer_largeur_pile(&depart->rouge, animaux, 5);
    int w_bd = calculer_largeur_pile(&arrivee->bleu, animaux, 4);
    int w_rd = calculer_largeur_pile(&arrivee->rouge, animaux, 5);

    int hauteur = nb_animaux;

    for (int h = hauteur - 1; h >= 0; h--) {
        if (h < depart->bleu.nb) printf("%-*s", w_bg, animaux[depart->bleu.animaux_ids[h]].nom);
        else printf("%-*s", w_bg, "");
        printf("  ");
        if (h < depart->rouge.nb) printf("%-*s", w_rg, animaux[depart->rouge.animaux_ids[h]].nom);
        else printf("%-*s", w_rg, "");

        printf("       ");

        if (h < arrivee->bleu.nb) printf("%-*s", w_bd, animaux[arrivee->bleu.animaux_ids[h]].nom);
        else printf("%-*s", w_bd, "");
        printf("  ");
        if (h < arrivee->rouge.nb) printf("%-*s", w_rd, animaux[arrivee->rouge.animaux_ids[h]].nom);
        else printf("%-*s", w_rd, "");
        printf("\n");
    }

    printf("%-*s", w_bg, "----"); printf("  ");
    printf("%-*s", w_rg, "----");
    printf("  ==>  ");
    printf("%-*s", w_bd, "----"); printf("  ");
    printf("%-*s", w_rd, "----");
    printf("\n");

    printf("%-*s  %-*s       %-*s  %-*s\n\n",
        w_bg, "BLEU", w_rg, "ROUGE",
        w_bd, "BLEU", w_rd, "ROUGE");
}

void afficher_commandes_autorisees(Config* cfg) {
    for (int i = 0; i < cfg->nb_ordres; i++) {
        char* code = cfg->ordres_dispos[i];
        char desc[20] = "";

        if (strcmp(code, "KI") == 0) strcpy(desc, "(B -> R)");
        else if (strcmp(code, "LO") == 0) strcpy(desc, "(B <- R)");
        else if (strcmp(code, "SO") == 0) strcpy(desc, "(B <-> R)");
        else if (strcmp(code, "NI") == 0) strcpy(desc, "(B ^)");
        else if (strcmp(code, "MA") == 0) strcpy(desc, "(R ^)");

        printf("%s %s", code, desc);

        if (i < cfg->nb_ordres - 1) printf(" | ");
        else printf("\n\n");
    }
}