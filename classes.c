#include "classes.h"
#include "nova_classe.h"
#include "data_access.h"

static GtkBuilder *builder;
static GtkWidget *win_classes, *drp_classes, *btn_nova_classe, *btn_list_classe, *btn_fechar, *list_itens, *entry_nome_classe;
static GtkSingleSelection *single_selection_classes;
static GtkNoSelection *no_selection_itens;

static const char * get_item_label_dropdown_callback(gpointer this_object, guint n_values, const GValue *values, gpointer user_data)
{
    GtkStringList *list = GTK_STRING_LIST(this_object);
    return g_strdup(gtk_string_list_get_string(list, 1));
}

void init_classes()
{
    GtkColumnViewColumn* column;
    
    builder = gtk_builder_new();
    gtk_builder_add_from_file(builder, "classes.ui", NULL);

    single_selection_classes = GTK_SINGLE_SELECTION(gtk_builder_get_object(builder, "single_selection_classes"));
    no_selection_itens = GTK_NO_SELECTION(gtk_builder_get_object(builder, "no_selection_itens"));

    win_classes = GTK_WIDGET(gtk_builder_get_object(builder, "win_classes"));

    drp_classes = GTK_WIDGET(gtk_builder_get_object(builder, "drp_classes"));

    GtkExpression *expression = gtk_cclosure_expression_new(G_TYPE_STRING, NULL, 0, NULL, (GCallback)get_item_label_dropdown_callback, NULL, NULL);
    gtk_drop_down_set_expression(GTK_DROP_DOWN(drp_classes), expression);
    g_object_bind_property_full(drp_classes, "selected-item", no_selection_itens, "model", G_BINDING_DEFAULT, (GBindingTransformFunc)get_selected_classe, NULL, NULL, NULL);

    btn_nova_classe = GTK_WIDGET(gtk_builder_get_object(builder, "btn_nova_classe"));
    g_signal_connect(btn_nova_classe, "clicked", G_CALLBACK(nova_classe), NULL);

    btn_list_classe = GTK_WIDGET(gtk_builder_get_object(builder, "btn_list_classe"));

    btn_fechar = GTK_WIDGET(gtk_builder_get_object(builder, "btn_fechar"));
    g_signal_connect(btn_fechar, "clicked", G_CALLBACK(fechar), NULL);

    list_itens = GTK_WIDGET(gtk_builder_get_object(builder, "list_itens"));

    entry_nome_classe = GTK_WIDGET(gtk_builder_get_object(builder, "entry_nome_classe"));

    char *column_names[] = {"Id", "Código", "Nome", "Descrição", "Quantidade", "UN"};

    GtkListItemFactory *factories[6];
    for ( int i = 0; i < 6; i++ )
		factories[i] = gtk_signal_list_item_factory_new();

    g_signal_connect( factories[0], "setup", G_CALLBACK( column_setup_itens ), NULL );
	g_signal_connect( factories[0], "bind", G_CALLBACK( column_bind_itens), column_names[0] );
    g_signal_connect( factories[1], "setup", G_CALLBACK( column_setup_itens ), NULL );
    g_signal_connect( factories[1], "bind", G_CALLBACK( column_bind_itens ), column_names[1] );
    g_signal_connect( factories[2], "setup", G_CALLBACK( column_setup_itens ), NULL );
    g_signal_connect( factories[2], "bind", G_CALLBACK( column_bind_itens ), column_names[2] );
    g_signal_connect( factories[3], "setup", G_CALLBACK( column_setup_itens ), NULL );
    g_signal_connect( factories[3], "bind", G_CALLBACK( column_bind_itens ), column_names[3] );
    g_signal_connect( factories[4], "setup", G_CALLBACK( column_setup_itens ), NULL );
    g_signal_connect( factories[4], "bind", G_CALLBACK( column_bind_itens ), column_names[4] );
    g_signal_connect( factories[5], "setup", G_CALLBACK( column_setup_itens ), NULL );
    g_signal_connect( factories[5], "bind", G_CALLBACK( column_bind_itens ), column_names[5] );

    for ( int i = 0; i < 6; i++ )
    {
		column = gtk_column_view_column_new( column_names[i], factories[i] );
		gtk_column_view_append_column( GTK_COLUMN_VIEW( list_itens), column );
	}


    get_classes();

    gtk_window_present(GTK_WINDOW(win_classes));
}

static gboolean get_selected_classe(GObject *binding, GValue *source_value, GValue *target_value, gpointer user_data)
{
    GtkStringList *list_classe = GTK_STRING_LIST(g_value_get_object(source_value));
    GListStore *store = g_list_store_new(G_TYPE_OBJECT);
    char *idclasse = (char*)gtk_string_list_get_string(list_classe, 0);
    char *classe = (char*)gtk_string_list_get_string(list_classe, 2);

    gtk_editable_set_text(GTK_EDITABLE(entry_nome_classe), classe);
    
    store = GetItemClasse(idclasse);

    gtk_no_selection_set_model(GTK_NO_SELECTION(no_selection_itens), G_LIST_MODEL(store));
    
    return false;
}

void get_classes()
{
    GListStore *store = g_list_store_new(G_TYPE_OBJECT);

    store = GetClasses();

    gtk_single_selection_set_model(GTK_SINGLE_SELECTION(single_selection_classes), G_LIST_MODEL(store));

    gtk_drop_down_set_model(GTK_DROP_DOWN(drp_classes), G_LIST_MODEL(store));

}

static void column_setup_itens(GtkSignalListItemFactory* self, GObject* list_item, gpointer user_data)
{
    GtkWidget *label = gtk_label_new( "" );
	gtk_list_item_set_child( GTK_LIST_ITEM(list_item), label );
}

static void column_bind_itens(GtkSignalListItemFactory* self, GtkListItem* list_item, gpointer user_data)
{
    GtkWidget *label;
	char *column_name = (char*)user_data;
    
    GtkStringList *item = gtk_list_item_get_item(list_item);

    if (strcmp(column_name, "Id") == 0)
    {
        label = gtk_list_item_get_child(list_item);
        gtk_label_set_text(GTK_LABEL(label), gtk_string_list_get_string(item, 0));
        gtk_widget_set_halign (label, GTK_ALIGN_END);
    }

    if (strcmp(column_name, "Código") == 0)
    {
        label = gtk_list_item_get_child(list_item);
        gtk_label_set_text(GTK_LABEL(label), gtk_string_list_get_string(item, 1));
        gtk_widget_set_halign (label, GTK_ALIGN_END);
    }

    if (strcmp(column_name, "Nome") == 0)
    {
        label = gtk_list_item_get_child(list_item);
        g_object_set(label, "label", gtk_string_list_get_string(item, 2), NULL);
        gtk_widget_set_halign (label, GTK_ALIGN_START);
    }

    if (strcmp(column_name, "Descrição") == 0)
    {
        label = gtk_list_item_get_child(list_item);
        g_object_set(label, "label", gtk_string_list_get_string(item, 3), NULL);
        gtk_widget_set_halign (label, GTK_ALIGN_START);
    }


    if (strcmp(column_name, "Quantidade") == 0)
    {
        label = gtk_list_item_get_child(list_item);
        g_object_set(label, "label", gtk_string_list_get_string(item, 4), NULL);
        gtk_widget_set_halign (label, GTK_ALIGN_END);
    }

    if (strcmp(column_name, "UN") == 0)
    {
        label = gtk_list_item_get_child(list_item);
        g_object_set(label, "label", gtk_string_list_get_string(item, 5), NULL);
        gtk_widget_set_halign (label, GTK_ALIGN_START);
    }

    if (strcmp(column_name, "Classe") == 0)
    {
        label = gtk_list_item_get_child(list_item);
        g_object_set(label, "label", gtk_string_list_get_string(item, 6), NULL);
        gtk_widget_set_halign (label, GTK_ALIGN_START);
    }

}

static void nova_classe()
{
    init_nova_classe();
}

static void fechar(GtkWidget *widget, gpointer user_data)
{
    gtk_window_destroy(GTK_WINDOW(win_classes));
}
