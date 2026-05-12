#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <dlfcn.h>
#include "../include/processus.h"

int lire_fichier(const char* nom, Processus* tab) {
    FILE* f = fopen(nom, "r");
    if (!f) return -1;
    char ligne[256]; 
    int c = 0;
    while (fgets(ligne, sizeof(ligne), f)) {
        if (ligne[0] == '\n' || ligne[0] == '#' || ligne[0] == '\r') continue;
        sscanf(ligne, "%s %d %d %d", tab[c].nom, &tab[c].date_arrivee, &tab[c].duree_cpu, &tab[c].priorite);
        c++;
    }
    fclose(f); 
    return c;
}

int main(int argc, char* argv[]) {
    if (argc < 2) { 
        printf("Usage: %s <config.txt>\n", argv[0]); 
        return 1; 
    }
    
    Processus proc[100];
    int nb = lire_fichier(argv[1], proc);
    
    DIR* dir = opendir("politiques");
    struct dirent* ent;
    char pols[20][256]; 
    int nb_pol = 0;
    
    printf("=== MENU DES POLITIQUES ===\n");
    while ((ent = readdir(dir)) != NULL) {
        if (strstr(ent->d_name, ".so")) {
            strcpy(pols[nb_pol], ent->d_name);
            printf("%d. %s\n", nb_pol + 1, pols[nb_pol]);
            nb_pol++;
        }
    }
    closedir(dir);

    int choix; 
    printf("Choix: "); 
    scanf("%d", &choix);
    
    char path[512]; 
    sprintf(path, "./politiques/%s", pols[choix-1]);

    void* handle = dlopen(path, RTLD_LAZY);
    FonctionOrdonnancement ordonner = (FonctionOrdonnancement)dlsym(handle, "ordonner");
    
    ordonner(proc, nb);
    dlclose(handle);
    return 0;
}
