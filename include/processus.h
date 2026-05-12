#ifndef PROCESSUS_H
#define PROCESSUS_H

typedef struct {
    char nom[32];
    int date_arrivee;
    int duree_cpu;
    int priorite;
    int temps_debut;
    int temps_attente;
    int temps_rotation;
} Processus;

typedef void (*FonctionOrdonnancement)(Processus* processus, int nb_processus);

#endif
