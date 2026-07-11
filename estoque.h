#ifndef ESTOQUE_H
#define ESTOQUE_H

#include <gtk/gtk.h>
#include <string.h>
#include <adwaita.h>

void init_estoque();
static void fechar(GtkWidget *widget, gpointer user_data);
static void buscar(GtkWidget *widget, gpointer user_data);
static void limpar(GtkWidget *widget, gpointer user_data);
static void get_item(GtkWidget *widget, gpointer user_data);
static void entrada(GtkWidget *widget, gpointer user_data);
static void saida(GtkWidget *widget, gpointer user_data);

static void column_setup_itens(GtkSignalListItemFactory* self, GObject* list_item, gpointer user_data);
static void column_bind_itens(GtkSignalListItemFactory* self, GtkListItem* list_item, gpointer user_data);

#endif
