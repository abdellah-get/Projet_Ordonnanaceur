#include <stdio.h>
#include "../include/processus.h"

void ordonner(Processus* processus, int nb_processus) {
    int temps = 0, termines = 0, restant[100], q = 2;
    for (int i=0; i<nb_processus; i++) restant[i] = processus[i].duree_cpu;
    printf("\n--- EXECUTION ROUND ROBIN (Q=%d) ---\n", q);
    while (termines < nb_processus) {
        int exec = 0;
        for (int i = 0; i < nb_processus; i++) {
            if (processus[i].date_arrivee <= temps && restant[i] > 0) {
                exec = 1;
                int t_exec = (restant[i] > q) ? q : restant[i];
                printf("[T=%02d] Executing %s for %d units\n", temps, processus[i].nom, t_exec);
                temps += t_exec; 
                restant[i] -= t_exec;
                if (restant[i] == 0) {
                    termines++;
                    processus[i].temps_rotation = temps - processus[i].date_arrivee;
                    processus[i].temps_attente = processus[i].temps_rotation - processus[i].duree_cpu;
                }
            }
        }
        if (!exec) temps++;
    }
}
