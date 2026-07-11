#ifndef CLASSES_H
#define CLASSES_H

#include <gtk/gtk.h>
#include <string.h>
#include <adwaita.h>

void init_classes();
static void fechar(GtkWidget *widget, gpointer user_data);
static gboolean get_selected_classe(GObject *binding, GValue *source_value, GValue *target_value, gpointer user_data);
void get_classes();
static void column_setup_itens(GtkSignalListItemFactory* self, GObject* list_item, gpointer user_data);
static void column_bind_itens(GtkSignalListItemFactory* self, GtkListItem* listitem, gpointer user_data);
static void nova_classe();

#endif
