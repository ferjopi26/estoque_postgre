#include "nova_classe.h"
#include "data_access.h"
#include "classes.h"

static GtkBuilder *builder;
static GtkWidget *win_nova_classe, *entry_codigo, *entry_classe, *btn_fechar, *btn_salvar, *btn_fechar;

void init_nova_classe()
{
    builder = gtk_builder_new();
    gtk_builder_add_from_file(builder, "nova_classe.ui", NULL);

    win_nova_classe = GTK_WIDGET(gtk_builder_get_object(builder, "win_nova_classe"));

    entry_codigo = GTK_WIDGET(gtk_builder_get_object(builder, "entry_codigo"));
    entry_classe = GTK_WIDGET(gtk_builder_get_object(builder, "entry_classe"));

    btn_fechar = GTK_WIDGET(gtk_builder_get_object(builder, "btn_fechar"));
    g_signal_connect(btn_fechar, "clicked", G_CALLBACK(fechar), NULL);

    btn_salvar = GTK_WIDGET(gtk_builder_get_object(builder, "btn_salvar"));
    g_signal_connect(btn_salvar, "clicked", G_CALLBACK(salvar), NULL);

    gtk_window_present(GTK_WINDOW(win_nova_classe));
}

static void fechar(GtkWidget *widget, gpointer user_data)
{
    gtk_window_destroy(GTK_WINDOW(win_nova_classe));
}

static void salvar(GtkWidget *widget, gpointer user_data)
{
    GtkStringList *list;
    const char *codigo = gtk_editable_get_text(GTK_EDITABLE(entry_codigo));
    const char *classe = gtk_editable_get_text(GTK_EDITABLE(entry_classe));
    
    const char *array[] = {codigo, classe, NULL};
    list = gtk_string_list_new ((const char* const*) array);
    
    char *message = InsertNovaClasse(list);

    info_message("Nova Classe", message);

    get_classes();
}

static void info_message(char *title, char *message)
{
    AdwDialog *dialog;

    dialog = adw_alert_dialog_new (title, NULL);

    adw_alert_dialog_format_body (ADW_ALERT_DIALOG (dialog), message);

    adw_alert_dialog_add_responses (ADW_ALERT_DIALOG (dialog), "close",  ("_Fechar"), NULL);

    adw_alert_dialog_set_response_appearance (ADW_ALERT_DIALOG (dialog), "close", ADW_RESPONSE_SUGGESTED);

    adw_alert_dialog_set_default_response (ADW_ALERT_DIALOG (dialog), "close");
    adw_alert_dialog_set_close_response (ADW_ALERT_DIALOG (dialog), "close");

    g_signal_connect (dialog, "response", G_CALLBACK (response_close_cb), dialog);

    adw_dialog_present (dialog, GTK_WIDGET(win_nova_classe));
}

static void response_close_cb(AdwMessageDialog* self, gchar* response, gpointer user_data)
{
    //search_item(NULL, NULL);
}
