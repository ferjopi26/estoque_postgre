#ifndef NOVO_ITEM_H
#define NOVO_ITEM_H

#include <gtk/gtk.h>
#include <string.h>
#include <adwaita.h>

void init_novo_item();
static void fechar(GtkWidget *widget, gpointer user_data);
static void salvar(GtkWidget *widget, gpointer user_data);
static void limpar(GtkWidget *widget, gpointer user_data);

static void get_classe();

#endif
