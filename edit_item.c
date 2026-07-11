#include "edit_item.h"
#include "data_access.h"
#include "message_dialog.h"
#include "itens.h"

static GtkBuilder *builder;
static GtkWidget *win_edit_item, *entry_codigo, *entry_nome, *txt_descricao, *entry_un, *drp_classe, *btn_fechar, *btn_salvar, *btn_excluir;
static GtkTextBuffer *bfr_descricao;
static GtkSingleSelection *single_selection_classe;
static GtkStringList *item;
static const char *iditem, *idclasse;

static const char * get_item_label_dropdown_callback(gpointer this_object, guint n_values, const GValue *values, gpointer user_data)
{
    GtkStringList *list = GTK_STRING_LIST(this_object);
    return g_strdup(gtk_string_list_get_string(list, 1));
}

void init_edit_item(GtkStringList *list)
{
    item = list;
    iditem = gtk_string_list_get_string(item, 0);
    idclasse = gtk_string_list_get_string(item, 7);

    builder = gtk_builder_new();
    gtk_builder_add_from_file(builder, "edit_item.ui", NULL);

    win_edit_item = GTK_WIDGET(gtk_builder_get_object(builder, "win_edit_item"));

    entry_codigo = GTK_WIDGET(gtk_builder_get_object(builder, "entry_codigo"));
    entry_nome = GTK_WIDGET(gtk_builder_get_object(builder, "entry_nome"));
    txt_descricao = GTK_WIDGET(gtk_builder_get_object(builder, "txt_descricao"));
    entry_un = GTK_WIDGET(gtk_builder_get_object(builder, "entry_un"));

    drp_classe = GTK_WIDGET(gtk_builder_get_object(builder, "drp_classe"));

    GtkExpression *expression = gtk_cclosure_expression_new(G_TYPE_STRING, NULL, 0, NULL, (GCallback)get_item_label_dropdown_callback, NULL, NULL);
    gtk_drop_down_set_expression(GTK_DROP_DOWN(drp_classe), expression);

    btn_fechar = GTK_WIDGET(gtk_builder_get_object(builder, "btn_fechar"));
    g_signal_connect(btn_fechar, "clicked", G_CALLBACK(fechar), NULL);

    btn_salvar = GTK_WIDGET(gtk_builder_get_object(builder, "btn_salvar"));
    g_signal_connect(btn_salvar, "clicked", G_CALLBACK(salvar), NULL);

    btn_excluir = GTK_WIDGET(gtk_builder_get_object(builder, "btn_excluir"));
    g_signal_connect(btn_excluir, "clicked", G_CALLBACK(excluir), NULL);

    bfr_descricao = GTK_TEXT_BUFFER(gtk_builder_get_object(builder, "bfr_descricao"));

    single_selection_classe = GTK_SINGLE_SELECTION(gtk_builder_get_object(builder, "single_selection_classe"));

    get_classe();

    fill_data();

    gtk_window_present(GTK_WINDOW(win_edit_item));
}

static void get_classe()
{
    GListModel *model;
    GtkStringList *list;
    guint n_itens;
    const char * selected_item;
    GListStore *store = g_list_store_new(G_TYPE_OBJECT);

    store = GetClasses();

    gtk_single_selection_set_model(GTK_SINGLE_SELECTION(single_selection_classe), G_LIST_MODEL(store));

    gtk_drop_down_set_model(GTK_DROP_DOWN(drp_classe), G_LIST_MODEL(store));
    
    selected_item = gtk_string_list_get_string(item, 7);
    
    model = gtk_drop_down_get_model(GTK_DROP_DOWN(drp_classe));
    n_itens = g_list_model_get_n_items(model);

    for (int i = 0; i < n_itens; i++)
    {
        GtkStringList *list = g_list_model_get_item(model, i);

        if(strcmp(gtk_string_list_get_string(list, 0), selected_item) == 0)
        {
            gtk_drop_down_set_selected(GTK_DROP_DOWN(drp_classe), i);
            break;
        }
    }

}

static void fill_data()
{
    gtk_editable_set_text(GTK_EDITABLE(entry_codigo), gtk_string_list_get_string(item, 1));
    gtk_editable_set_text(GTK_EDITABLE(entry_nome), gtk_string_list_get_string(item, 2));
    gtk_text_buffer_set_text (bfr_descricao, gtk_string_list_get_string(item, 3), -1);
    gtk_editable_set_text(GTK_EDITABLE(entry_un), gtk_string_list_get_string(item, 5));
}

static void fechar(GtkWidget *widget, gpointer user_data)
{
    gtk_window_destroy(GTK_WINDOW(win_edit_item));
}

static void salvar(GtkWidget *widget, gpointer user_data)
{
    GtkTextIter start, end;
    char *message;

    const char *codigo = gtk_editable_get_text(GTK_EDITABLE(entry_codigo));
    const char *nome = gtk_editable_get_text(GTK_EDITABLE(entry_nome));

    gtk_text_buffer_get_bounds(bfr_descricao, &start, &end);
    char *descricao = gtk_text_buffer_get_text (GTK_TEXT_BUFFER(bfr_descricao), &start, &end, FALSE);

    const char *un = gtk_editable_get_text(GTK_EDITABLE(entry_un));
    GtkStringList *list_classe = gtk_drop_down_get_selected_item(GTK_DROP_DOWN(drp_classe));
    const char *idclasse = gtk_string_list_get_string(list_classe, 0);
    //printf("%s\n", idclasse);

    char *array[] = {(char*)iditem, (char*)codigo, (char*)nome, (char*)descricao, (char*)un, (char*)idclasse, NULL};
    GtkStringList *list_edit_item = gtk_string_list_new ((const char* const*) array);

    message = UpdateItem(list_edit_item);

    message_info("Atualizar Item", message, win_edit_item);

    get_itens();

}

static void excluir(GtkWidget *widget, gpointer user_data)
{
    typedef void (*CallbackFunction)(void);
    
    char *message;

    const char *codigo = gtk_editable_get_text(GTK_EDITABLE(entry_codigo));
    const char *nome = gtk_editable_get_text(GTK_EDITABLE(entry_nome));

    message = g_strdup_printf("O item %s %s será excluído.", codigo, nome);

    message_alert("Atualizar Item", message, win_edit_item, &delete_item);
}

static void delete_item()
{
    char *message = DeleteItem(iditem);

    message_info("Atualizar Item", message, win_edit_item);

    get_itens();

}
