#ifndef ITENS_H
#define ITENS_H

#include <gtk/gtk.h>
#include <string.h>
#include <adwaita.h>

void init_itens(GApplication *app);
void get_itens();
static void create_mainmenu();

static void column_setup_itens(GtkSignalListItemFactory* self, GObject* list_item, gpointer user_data);
static void column_bind_itens(GtkSignalListItemFactory* self, GtkListItem* list_item, gpointer user_data);
static void get_item(GtkWidget *widget, gpointer user_data);
static void limpar(GtkWidget *widget, gpointer user_data);
static void get_selected_item(GtkWidget *widget, gpointer user_data);
static void listagem_itens(GtkWidget *widget, gpointer user_data);

static void quit(GSimpleAction *action, GVariant *parameter, gpointer user_data);
static void novo_item(GSimpleAction *action, GVariant *parameter, gpointer user_data);
static void classes(GSimpleAction *action, GVariant *parameter, gpointer user_data);
static void movimento(GSimpleAction *action, GVariant *parameter, gpointer user_data);
static void estoque(GSimpleAction *action, GVariant *parameter, gpointer user_data);

#endif
