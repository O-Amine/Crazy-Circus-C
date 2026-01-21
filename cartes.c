/**
* @file cartes.c
* @brief Définitions des fonctions qui gèrent le système de génération du deck de cartes objectifs.
*/ 
#pragma warning (disable : 4996 6001 6011 6031 6054 6308 28182)
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <assert.h>
#include "cartes.h"

unsigned long long factorielle(int n) {
    if (n <= 1) return 1;
    return n * factorielle(n - 1);
}

void swap_int(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void ecrire_A(int* A, int n, Position* deck, int* idx, int nb_animaux) {
    for (int split = 0; split <= n; split++) {
        init_position(&deck[*idx], nb_animaux);

        for (int i = 0; i < split; i++) empiler(&deck[*idx].bleu, A[i]);
        for (int i = split; i < n; i++) empiler(&deck[*idx].rouge, A[i]);

        (*idx)++;
    }
}

Position* generer_cartes(Config* cfg, int* nb_cartes_out) {
    int n = cfg->nb_animaux;

    unsigned long long nb_perms = factorielle(n);
    unsigned long long total_cartes = nb_perms * (n + 1);

    Position* deck = (Position*)malloc(sizeof(Position) * total_cartes);
    if (!deck) {
        printf("Erreur fatale : Pas assez de RAM pour generer %llu cartes !\n", total_cartes);
        exit(1);
    }

    *nb_cartes_out = (int)total_cartes;

    int* A = (int*)malloc(sizeof(int) * n);
    for (int k = 0; k < n; k++) A[k] = cfg->animaux[k].id;

    int* compteur = (int*)calloc(n, sizeof(int));

    int idx_deck = 0;

    ecrire_A(A, n, deck, &idx_deck, n);

    int i = 0;
    while (i < n) {
        if (compteur[i] < i) {
            if (i % 2 == 0) swap_int(&A[0], &A[i]);
            else swap_int(&A[compteur[i]], &A[i]);

            ecrire_A(A, n, deck, &idx_deck, n);
            compteur[i]++;
            i = 0;
        }
        else {
            compteur[i] = 0;
            i++;
        }
    }

    free(A);
    free(compteur);
    return deck;
}

void melanger_cartes(Position* deck, int nb) {
    srand((unsigned int)time(NULL));

    for (int i = nb - 1; i > 0; i--) {
        int j = rand() % (i + 1);

        Position temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void liberer_deck(Position* deck, int nb_cartes) {
    for (int i = 0; i < nb_cartes; i++) {
        liberer_position(&deck[i]);
    }
    free(deck);
}

/**
@brief Test unitaire : vérifie que l'algorithme de Heap génère le bon nombre de cartes.
*/
void test_cartes() {
    Config cfg;
    cfg.nb_animaux = 3;
    cfg.animaux = malloc(sizeof(Animal) * 3);
    for (int i = 0; i < 3; i++) cfg.animaux[i].id = i;

    int nb_cartes;
    Position* deck = generer_cartes(&cfg, &nb_cartes);

    assert(nb_cartes == 24);
    assert(deck != NULL);

    liberer_deck(deck, nb_cartes);
    free(cfg.animaux);
}