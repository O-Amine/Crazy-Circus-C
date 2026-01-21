/**
 * @file joueur.c
 * @brief Définitions des fonctions du fichier joueur.h
 */
#pragma warning (disable : 4996 6001 6011 6031 6054 6308 28182)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "joueur.h"

char* mon_strdup_j(const char* s) {
    size_t len = strlen(s) + 1;
    char* p = (char*)malloc(len);
    if (p) 
        memcpy(p, s, len);
    return p;
}

Joueur* initialiser_joueurs(int nb_joueurs, char** argv) {
    Joueur* j = (Joueur*)malloc(sizeof(Joueur) * nb_joueurs);
    if (!j) return NULL;

    for (int i = 0; i < nb_joueurs; i++) {
        j[i].nom = mon_strdup_j(argv[i + 1]);
        j[i].score = 0;
        j[i].statut = EN_LICE;
    }
    return j;
}

void liberer_joueurs(Joueur* joueurs, int nb_joueurs) {
    if (!joueurs) return;
    for (int i = 0; i < nb_joueurs; i++) {
        if (joueurs[i].nom) free(joueurs[i].nom);
    }
    free(joueurs);
}

void reset_statut_tour(Joueur* joueurs, int nb_joueurs) {
    for (int i = 0; i < nb_joueurs; i++) joueurs[i].statut = EN_LICE;
}

int trouver_joueur(Joueur* joueurs, int nb, char* nom) {
    for (int i = 0; i < nb; i++) {
        if (strcmp(joueurs[i].nom, nom) == 0) return i;
    }
    return -1;
}

int comparateur(const void* a, const void* b) {
    const Joueur* j1 = (const Joueur*)a;
    const Joueur* j2 = (const Joueur*)b;

    if (j1->score != j2->score) {
        return j2->score - j1->score;
    }

    return strcmp(j1->nom, j2->nom);
}

void afficher_classement(Joueur* joueurs, int nb_joueurs) {
    qsort(joueurs, nb_joueurs, sizeof(Joueur), comparateur);

    for (int i = 0; i < nb_joueurs; i++) {
        printf("%s %d\n", joueurs[i].nom, joueurs[i].score);
    }
}


/**
*@brief Test unitaire: test la validité de l'initialisation, la gestion du statut et la recherche par nom.
*/
void test_joueur() {
    char* argv[] = { "./SAE_Periode_B", "Amine", "Yassa" };
    int nb = 2;

    Joueur* tab = initialiser_joueurs(nb, argv);
    assert(tab != NULL);
    assert(strcmp(tab[0].nom, "Amine") == 0);
    assert(tab[0].score == 0);
    assert(tab[0].statut == EN_LICE);

    int idx = trouver_joueur(tab, nb, "Yassa");
    assert(idx == 1);
    idx = trouver_joueur(tab, nb, "Inconnu");
    assert(idx == -1);

    tab[0].statut = ELIMINE;
    reset_statut_tour(tab, nb);
    assert(tab[0].statut == EN_LICE);

    liberer_joueurs(tab, nb);
}