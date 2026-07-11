#ifndef EDIT_ITEM_H
#define EDIT_ITEM_H

#include <gtk/gtk.h>
#include <string.h>
#include <adwaita.h>

void init_edit_item(GtkStringList *list);
static void get_classe();
static void fill_data();

static void fechar(GtkWidget *widget, gpointer user_data);
static void salvar(GtkWidget *widget, gpointer user_data);
static void excluir(GtkWidget *widget, gpointer user_data);
static void delete_item();

#endif
