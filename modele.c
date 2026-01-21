/**
 * @file modele.c
 * @brief Définitions des fonctions pour la manipulation des piles d'animaux.
 */
#pragma warning (disable : 4996 6001 6011 6031 6054 6308 28182)
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <assert.h>
#include "modele.h"

void init_position(Position* p, int nb_animaux_total) {
    p->bleu.animaux_ids = (int*)malloc(sizeof(int) * nb_animaux_total);
    p->bleu.nb = 0;
    p->bleu.capacite = nb_animaux_total;

    p->rouge.animaux_ids = (int*)malloc(sizeof(int) * nb_animaux_total);
    p->rouge.nb = 0;
    p->rouge.capacite = nb_animaux_total;
}

void liberer_position(Position* p) {
    if (p->bleu.animaux_ids) free(p->bleu.animaux_ids);
    if (p->rouge.animaux_ids) free(p->rouge.animaux_ids);
}

void copier_position(Position* dest, Position* src, int nb_animaux_total) {
    dest->bleu.nb = src->bleu.nb;
    dest->rouge.nb = src->rouge.nb;

    memcpy(dest->bleu.animaux_ids, src->bleu.animaux_ids, src->bleu.nb * sizeof(int));
    memcpy(dest->rouge.animaux_ids, src->rouge.animaux_ids, src->rouge.nb * sizeof(int));
}

void empiler(Pile* p, int id) {
    if (p->nb < p->capacite) {
        p->animaux_ids[p->nb] = id;
        p->nb++;
    }
}

int depiler(Pile* p) {
    if (p->nb > 0) {
        p->nb--;
        return p->animaux_ids[p->nb];
    }
    return -1;
}

int sont_identiques(Position p1, Position p2) {
    if (p1.bleu.nb != p2.bleu.nb || p1.rouge.nb != p2.rouge.nb) return 0;

    if (memcmp(p1.bleu.animaux_ids, p2.bleu.animaux_ids, p1.bleu.nb * sizeof(int)) != 0) return 0;
    if (memcmp(p1.rouge.animaux_ids, p2.rouge.animaux_ids, p1.rouge.nb * sizeof(int)) != 0) return 0;

    return 1;
}

int executer_ordre(Position* p, char* ordre) {
    if (strncmp(ordre, "KI", 2) == 0) {
        if (p->bleu.nb == 0) return 0;
        empiler(&p->rouge, depiler(&p->bleu));
        return 1;
    }
    if (strncmp(ordre, "LO", 2) == 0) {
        if (p->rouge.nb == 0) return 0;
        empiler(&p->bleu, depiler(&p->rouge));
        return 1;
    }
    if (strncmp(ordre, "SO", 2) == 0) {
        if (p->bleu.nb == 0 || p->rouge.nb == 0) return 0;
        int b = depiler(&p->bleu);
        int r = depiler(&p->rouge);
        empiler(&p->bleu, r);
        empiler(&p->rouge, b);
        return 1;
    }
    if (strncmp(ordre, "NI", 2) == 0) {
        if (p->bleu.nb < 2) return 0;

        int bas = p->bleu.animaux_ids[0];
        memmove(&p->bleu.animaux_ids[0], &p->bleu.animaux_ids[1], (p->bleu.nb - 1) * sizeof(int));
        p->bleu.animaux_ids[p->bleu.nb - 1] = bas;
        return 1;
    }
    if (strncmp(ordre, "MA", 2) == 0) {
        if (p->rouge.nb < 2) return 0;

        int bas = p->rouge.animaux_ids[0];
        memmove(&p->rouge.animaux_ids[0], &p->rouge.animaux_ids[1], (p->rouge.nb - 1) * sizeof(int));
        p->rouge.animaux_ids[p->rouge.nb - 1] = bas;
        return 1;
    }
    return 0;
}

/**
*@brief Test unitaire : test la validité de la manipulation des piles, la comparaison des positions et l'exécution des ordres de base.
*/
void test_modele() {
    Position p;
    init_position(&p, 5);

    assert(p.bleu.nb == 0);
    assert(p.rouge.nb == 0);

    empiler(&p.bleu, 0);
    empiler(&p.bleu, 1);
    assert(p.bleu.nb == 2);

    int tmp = depiler(&p.bleu);
    assert(tmp == 1);
    assert(p.bleu.nb == 1);

    Position p2;
    init_position(&p2, 5);
    empiler(&p2.bleu, 0);
    assert(sont_identiques(p, p2));

    int res = executer_ordre(&p, "KI");
    assert(res == 1);
    assert(p.bleu.nb == 0);
    assert(p.rouge.nb == 1);
    assert(p.rouge.animaux_ids[0] == 0);

    liberer_position(&p);
    liberer_position(&p2);
}