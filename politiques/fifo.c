#include <stdio.h>
#include "../include/processus.h"

void ordonner(Processus* processus, int nb_processus) {
    int temps = 0;
    printf("\n--- EXECUTION FIFO ---\n");
    for (int i = 0; i < nb_processus; i++) {
        if (temps < processus[i].date_arrivee) temps = processus[i].date_arrivee;
        processus[i].temps_debut = temps;
        printf("[T=%02d] Executing %s (Duration: %d)\n", temps, processus[i].nom, processus[i].duree_cpu);
        processus[i].temps_attente = temps - processus[i].date_arrivee;
        temps += processus[i].duree_cpu;
        processus[i].temps_rotation = processus[i].temps_attente + processus[i].duree_cpu;
    }
}
