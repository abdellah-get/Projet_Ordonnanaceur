#include <stdio.h>
#include <limits.h>
#include "../include/processus.h"

void ordonner(Processus* processus, int nb_processus) {
    int temps = 0, termines = 0, est_termine[100] = {0};
    printf("\n--- EXECUTION SJF ---\n");
    while (termines < nb_processus) {
        int idx = -1, min_cpu = INT_MAX;
        for (int i = 0; i < nb_processus; i++) {
            if (!est_termine[i] && processus[i].date_arrivee <= temps && processus[i].duree_cpu < min_cpu) {
                min_cpu = processus[i].duree_cpu; 
                idx = i;
            }
        }
        if (idx != -1) {
            processus[idx].temps_debut = temps;
            printf("[T=%02d] Executing %s (Duration: %d)\n", temps, processus[idx].nom, processus[idx].duree_cpu);
            processus[idx].temps_attente = temps - processus[idx].date_arrivee;
            temps += processus[idx].duree_cpu;
            processus[idx].temps_rotation = processus[idx].temps_attente + processus[idx].duree_cpu;
            est_termine[idx] = 1; 
            termines++;
        } else temps++;
    }
}
