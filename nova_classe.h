#ifndef NOVA_CLASSE_H
#define NOVA_CLASSE_H

#include <gtk/gtk.h>
#include <string.h>
#include <adwaita.h>

void init_nova_classe();
static void fechar(GtkWidget *widget, gpointer user_data);
static void salvar(GtkWidget *widget, gpointer user_data);

static void info_message(char *title, char *message);
static void response_close_cb(AdwMessageDialog* self, gchar* response, gpointer user_data);

#endif
