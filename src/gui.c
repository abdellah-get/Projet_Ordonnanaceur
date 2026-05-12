#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/processus.h"

#define MAX_PROC 100
#define QUANTUM 2

typedef struct {
    char nom[10];
    int debut;
    int fin;
} ExecutionStep;

Processus processus[MAX_PROC];
int nb_processus = 0;
ExecutionStep steps[500];
int nb_steps = 0;
int politique_actuelle = 0;

void calculer_fifo() {
    int temps_courant = 0;
    nb_steps = 0;
    for (int i = 0; i < nb_processus; i++) {
        if (temps_courant < processus[i].date_arrivee) 
            temps_courant = processus[i].date_arrivee;
        
        steps[nb_steps].debut = temps_courant;
        strcpy(steps[nb_steps].nom, processus[i].nom);
        temps_courant += processus[i].duree_cpu;
        steps[nb_steps].fin = temps_courant;
        nb_steps++;
    }
}

void calculer_sjf() {
    int temps_courant = 0;
    int termines = 0;
    int ready[MAX_PROC] = {0};
    int durees_restantes[MAX_PROC];
    for(int i = 0; i < nb_processus; i++) durees_restantes[i] = processus[i].duree_cpu;

    nb_steps = 0;
    while (termines < nb_processus) {
        int index_court = -1;
        int min_duree = 999;

        for (int i = 0; i < nb_processus; i++) {
            if (processus[i].date_arrivee <= temps_courant && !ready[i]) {
                if (processus[i].duree_cpu < min_duree) {
                    min_duree = processus[i].duree_cpu;
                    index_court = i;
                }
            }
        }

        if (index_court == -1) {
            temps_courant++;
            continue;
        }

        steps[nb_steps].debut = temps_courant;
        strcpy(steps[nb_steps].nom, processus[index_court].nom);
        temps_courant += processus[index_court].duree_cpu;
        steps[nb_steps].fin = temps_courant;
        ready[index_court] = 1;
        termines++;
        nb_steps++;
    }
}

void calculer_rr() {
    int temps_courant = 0;
    int durees_restantes[MAX_PROC];
    int termines = 0;
    for(int i = 0; i < nb_processus; i++) durees_restantes[i] = processus[i].duree_cpu;

    nb_steps = 0;
    while (termines < nb_processus) {
        int a_travaille = 0;
        for (int i = 0; i < nb_processus; i++) {
            if (processus[i].date_arrivee <= temps_courant && durees_restantes[i] > 0) {
                int execute = (durees_restantes[i] > QUANTUM) ? QUANTUM : durees_restantes[i];
                
                steps[nb_steps].debut = temps_courant;
                steps[nb_steps].fin = temps_courant + execute;
                strcpy(steps[nb_steps].nom, processus[i].nom);
                
                temps_courant += execute;
                durees_restantes[i] -= execute;
                if (durees_restantes[i] == 0) termines++;
                nb_steps++;
                a_travaille = 1;
            }
        }
        if (!a_travaille) temps_courant++;
    }
}

static gboolean on_draw_event(GtkWidget *widget, cairo_t *cr, gpointer user_data) {
    int x_offset = 50, y_offset = 50;
    int scale_x = 30, height = 40;

    if (politique_actuelle == 0) calculer_fifo();
    else if (politique_actuelle == 1) calculer_sjf();
    else calculer_rr();

    for (int i = 0; i < nb_steps; i++) {
        int color_id = steps[i].nom[1] % 5;
        if (color_id == 0) cairo_set_source_rgb(cr, 0.2, 0.6, 0.8);
        else if (color_id == 1) cairo_set_source_rgb(cr, 0.8, 0.4, 0.4);
        else cairo_set_source_rgb(cr, 0.4, 0.8, 0.4);

        int x = x_offset + (steps[i].debut * scale_x);
        int w = (steps[i].fin - steps[i].debut) * scale_x;
        
        int row = steps[i].nom[1] - '1'; 
        int y = y_offset + (row * (height + 10));

        cairo_rectangle(cr, x, y, w, height);
        cairo_fill_preserve(cr);
        cairo_set_source_rgb(cr, 0, 0, 0);
        cairo_stroke(cr);

        cairo_move_to(cr, x + 5, y + 25);
        cairo_show_text(cr, steps[i].nom);
    }
    return FALSE;
}

void on_combo_changed(GtkComboBox *combo, gpointer data) {
    politique_actuelle = gtk_combo_box_get_active(combo);
    gtk_widget_queue_draw(GTK_WIDGET(data));
}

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

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <config.txt>\n", argv[0]);
        return 1;
    }
    
    nb_processus = lire_fichier(argv[1], processus);
    if (nb_processus <= 0) return 1;
    
    gtk_init(&argc, &argv);
    GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    GtkWidget *draw_area = gtk_drawing_area_new();
    
    GtkWidget *combo = gtk_combo_box_text_new();
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo), "FIFO");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo), "SJF");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo), "Round Robin");
    gtk_combo_box_set_active(GTK_COMBO_BOX(combo), 0);

    g_signal_connect(combo, "changed", G_CALLBACK(on_combo_changed), draw_area);
    g_signal_connect(draw_area, "draw", G_CALLBACK(on_draw_event), NULL);
    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    gtk_box_pack_start(GTK_BOX(vbox), combo, FALSE, FALSE, 5);
    gtk_box_pack_start(GTK_BOX(vbox), draw_area, TRUE, TRUE, 5);
    gtk_container_add(GTK_CONTAINER(window), vbox);

    gtk_window_set_default_size(GTK_WINDOW(window), 800, 400);
    gtk_widget_show_all(window);
    gtk_main();
    return 0;
}
