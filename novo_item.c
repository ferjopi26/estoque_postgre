#include "novo_item.h"
#include "data_access.h"
#include "itens.h"
#include "message_dialog.h"

static GtkBuilder *builder;
static GtkWidget *win_novo_item, *entry_codigo, *entry_nome, *txt_descricao, *entry_un, *drp_classe, *btn_fechar, *btn_salvar, *btn_limpar;
static GtkTextBuffer *bfr_descricao;
static GtkSingleSelection *single_selection_classe;

static const char * get_item_label_dropdown_callback(gpointer this_object, guint n_values, const GValue *values, gpointer user_data)
{
    GtkStringList *list = GTK_STRING_LIST(this_object);
    return g_strdup(gtk_string_list_get_string(list, 1));
}

void init_novo_item()
{
    builder = gtk_builder_new();
    gtk_builder_add_from_file(builder, "novo_item.ui", NULL);

    win_novo_item = GTK_WIDGET(gtk_builder_get_object(builder, "win_novo_item"));

    drp_classe = GTK_WIDGET(gtk_builder_get_object(builder, "drp_classe"));

    GtkExpression *expression = gtk_cclosure_expression_new(G_TYPE_STRING, NULL, 0, NULL, (GCallback)get_item_label_dropdown_callback, NULL, NULL);
    gtk_drop_down_set_expression(GTK_DROP_DOWN(drp_classe), expression);

    entry_codigo = GTK_WIDGET(gtk_builder_get_object(builder, "entry_codigo"));
    entry_nome = GTK_WIDGET(gtk_builder_get_object(builder, "entry_nome"));
    txt_descricao = GTK_WIDGET(gtk_builder_get_object(builder, "txt_descricao"));
    entry_un = GTK_WIDGET(gtk_builder_get_object(builder, "entry_un"));

    bfr_descricao = GTK_TEXT_BUFFER(gtk_builder_get_object(builder, "bfr_descricao"));
    
    btn_fechar = GTK_WIDGET(gtk_builder_get_object(builder, "btn_fechar"));
    g_signal_connect(btn_fechar, "clicked", G_CALLBACK(fechar),NULL);
    
    btn_salvar = GTK_WIDGET(gtk_builder_get_object(builder, "btn_salvar"));
    g_signal_connect(btn_salvar, "clicked", G_CALLBACK(salvar), NULL);
    
    btn_limpar = GTK_WIDGET(gtk_builder_get_object(builder, "btn_limpar"));
    g_signal_connect(btn_limpar, "clicked", G_CALLBACK(limpar), NULL);

    get_classe();

    gtk_window_present(GTK_WINDOW(win_novo_item));
}

static void get_classe()
{
    GListStore *store = g_list_store_new(G_TYPE_OBJECT);

    store = GetClasses();

    gtk_single_selection_set_model(GTK_SINGLE_SELECTION(single_selection_classe), G_LIST_MODEL(store));

    gtk_drop_down_set_model(GTK_DROP_DOWN(drp_classe), G_LIST_MODEL(store));
}

static void fechar(GtkWidget *widget, gpointer user_data)
{
    gtk_window_destroy(GTK_WINDOW(win_novo_item));
}

static void salvar(GtkWidget *widget, gpointer user_data)
{
    GtkTextIter start, end;
    char *message;

    const char *codigo = gtk_editable_get_text(GTK_EDITABLE(entry_codigo));
    const char *nome = gtk_editable_get_text(GTK_EDITABLE(entry_nome));
    const char *un = gtk_editable_get_text(GTK_EDITABLE(entry_un));
    GtkStringList *list_classe = gtk_drop_down_get_selected_item(GTK_DROP_DOWN(drp_classe));
    const char *idclasse = gtk_string_list_get_string(list_classe, 0);

    gtk_text_buffer_get_bounds(bfr_descricao, &start, &end);
    char *descricao = gtk_text_buffer_get_text (GTK_TEXT_BUFFER(bfr_descricao), &start, &end, FALSE);

    char *array[] = {(char*)codigo, (char*)nome, (char*)descricao, (char*)un, (char*)idclasse, NULL};
    
    GtkStringList *list_novo_item = gtk_string_list_new ((const char* const*) array);

    message = InsertNovoItem(list_novo_item);

    printf("message %s\n", message);

    message_info("Novo Item", message, win_novo_item);

    get_itens();
}

static void limpar(GtkWidget *widget, gpointer user_data)
{
    GtkTextIter start, end;
    gtk_text_buffer_get_bounds(bfr_descricao, &start, &end);
    
    gtk_editable_set_text(GTK_EDITABLE(entry_codigo), "");
    gtk_editable_set_text(GTK_EDITABLE(entry_nome), "");
    gtk_text_buffer_set_text (bfr_descricao, "", 1);
    gtk_editable_set_text(GTK_EDITABLE(entry_un), "");
    
    gtk_widget_grab_focus(entry_codigo);
}
