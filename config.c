/**
 * @file config.
 * @brief Définitions des fonctions de chargement de la configuration du cirque.
 */

#pragma warning (disable : 4996 6001 6011 6031 6054 6308 28182)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "config.h"

char* mon_strdup(const char* s) {
    size_t len = strlen(s) + 1;
    char* p = (char*)malloc(len);
    if (p) 
        memcpy(p, s, len);
    return p;
}

int charger_config(const char* nom_fichier, Config* cfg) {
    FILE* f = fopen(nom_fichier, "r");
    if (!f) return 0;

    cfg->animaux = NULL;
    cfg->nb_animaux = 0;
    cfg->ordres_dispos = NULL;
    cfg->nb_ordres = 0;

    char mot[256];

    while (fscanf(f, "%255s", mot) == 1) {
        cfg->nb_animaux++;
        cfg->animaux = (Animal*)realloc(cfg->animaux, sizeof(Animal) * cfg->nb_animaux);
        cfg->animaux[cfg->nb_animaux - 1].nom = mon_strdup(mot);
        cfg->animaux[cfg->nb_animaux - 1].id = cfg->nb_animaux - 1;

        int c = fgetc(f);
        if (c == '\n' || c == '\r' || c == EOF) break;
        ungetc(c, f);
    }

    while (fscanf(f, "%255s", mot) == 1) {
        if (strcmp(mot, "KI") != 0 && strcmp(mot, "LO") != 0 &&
            strcmp(mot, "SO") != 0 && strcmp(mot, "NI") != 0 &&
            strcmp(mot, "MA") != 0) {
            printf("Erreur : L'ordre '%s' est inconnu. Les ordres doivent etre choisis parmi KI, LO, SO, NI, MA.\n", mot);
            fclose(f);
            exit(1);
        }

        cfg->nb_ordres++;
        cfg->ordres_dispos = (char**)realloc(cfg->ordres_dispos, sizeof(char*) * cfg->nb_ordres);
        cfg->ordres_dispos[cfg->nb_ordres - 1] = mon_strdup(mot);

        int c = fgetc(f);
        if (c == '\n' || c == '\r' || c == EOF) break;
        ungetc(c, f);
    }

    fclose(f);

    if (cfg->nb_animaux < 2) {
        printf("Erreur : Le fichier de configuration doit contenir au moins deux animaux.\n");
        exit(1);
    }
    if (cfg->nb_ordres < 3) {
        printf("Erreur : Le fichier de configuration doit proposer au moins trois ordres.\n");
        exit(1);
    }
    if (cfg->nb_ordres > 5) {
        printf("Erreur : Le fichier de configuration doit proposer au plus cinq ordres.\n");
        exit(1);
    }

    return 1;
}

void liberer_config(Config* cfg) {
    for (int i = 0; i < cfg->nb_animaux; i++) {
        free(cfg->animaux[i].nom);
    }
    free(cfg->animaux);

    for (int i = 0; i < cfg->nb_ordres; i++) {
        free(cfg->ordres_dispos[i]);
    }
    free(cfg->ordres_dispos);
}

/**
*@brief Test unitaire: test le chargement correct du fichier de configuration et l'allocation dynamique des noms.
*/
void test_config() {
    Config cfg;
    int res = charger_config("crazy.cfg", &cfg);

    if (res) {
        assert(cfg.nb_animaux >= 2);
        assert(cfg.animaux != NULL);
        assert(cfg.ordres_dispos != NULL);

        assert(strlen(cfg.animaux[0].nom) > 0);

        liberer_config(&cfg);
    }
}