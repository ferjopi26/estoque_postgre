#ifndef MESSAGE_DIALOG_H
#define MESSAGE_DIALOG_H

#include <gtk/gtk.h>
#include <string.h>
#include <adwaita.h>

typedef void (*CallbackFunction)(void);

void message_info(char *title, char *message, GtkWidget *parent);
void message_alert(char *title, char *message, GtkWidget *parent, CallbackFunction callback);
static void response_close_cb(AdwMessageDialog* self, gchar* response, gpointer user_data);
static void dialog_response (AdwAlertDialog *dialog, GAsyncResult *result, CallbackFunction callback);
static void show_file(GtkWidget *dialog, gchar *response, char *uri);

#endif
