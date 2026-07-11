#include "estoque.h"
#include "data_access.h"
#include "message_dialog.h"
#include <locale.h>
#include "itens.h"

static GtkBuilder *builder;
static GtkWidget *win_estoque, *entry_codigo, *entry_quantidade, *btn_buscar, *btn_limpar, *btn_fechar, *btn_entrada, *btn_saida, *list_item;
static GtkNoSelection *no_selection_item;
const char *iditem;
double quantidade;

void init_estoque()
{
    GtkColumnViewColumn* column;
    
    builder = gtk_builder_new();
    gtk_builder_add_from_file(builder, "estoque.ui", NULL);

    win_estoque = GTK_WIDGET(gtk_builder_get_object(builder, "win_estoque"));

    entry_codigo = GTK_WIDGET(gtk_builder_get_object(builder, "entry_codigo"));
    g_signal_connect(entry_codigo, "activate", G_CALLBACK(get_item), NULL);

    entry_quantidade = GTK_WIDGET(gtk_builder_get_object(builder, "entry_quantidade"));

    btn_buscar = GTK_WIDGET(gtk_builder_get_object(builder, "btn_buscar"));
    g_signal_connect(btn_buscar, "clicked", G_CALLBACK(get_item), NULL);

    btn_limpar = GTK_WIDGET(gtk_builder_get_object(builder, "btn_limpar"));
    g_signal_connect(btn_limpar, "clicked", G_CALLBACK(limpar), NULL);

    btn_fechar = GTK_WIDGET(gtk_builder_get_object(builder, "btn_fechar"));
    g_signal_connect(btn_fechar, "clicked", G_CALLBACK(fechar), NULL);

    btn_entrada = GTK_WIDGET(gtk_builder_get_object(builder, "btn_entrada"));
    g_signal_connect(btn_entrada, "clicked", G_CALLBACK(entrada), NULL);

    btn_saida = GTK_WIDGET(gtk_builder_get_object(builder, "btn_saida"));
    g_signal_connect(btn_saida, "clicked", G_CALLBACK(saida), NULL);

    list_item = GTK_WIDGET(gtk_builder_get_object(builder, "list_item"));

    no_selection_item = GTK_NO_SELECTION(gtk_builder_get_object(builder, "no_selection_item"));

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
		gtk_column_view_append_column( GTK_COLUMN_VIEW( list_item), column );
	}

    gtk_window_present(GTK_WINDOW(win_estoque));
}

static void fechar(GtkWidget *widget, gpointer user_data)
{
    gtk_window_destroy(GTK_WINDOW(win_estoque));
}

static void get_item(GtkWidget *widget, gpointer user_data)
{
    GListStore *store = g_list_store_new(G_TYPE_OBJECT);

    const char *codigo = gtk_editable_get_text(GTK_EDITABLE(entry_codigo));
    
    store = GetItem(codigo);
    
    gtk_no_selection_set_model(GTK_NO_SELECTION(no_selection_item), G_LIST_MODEL(store));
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
        iditem = gtk_string_list_get_string(item, 0);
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
        quantidade = atof(gtk_string_list_get_string(item, 4));
    }

    if (strcmp(column_name, "UN") == 0)
    {
        label = gtk_list_item_get_child(list_item);
        g_object_set(label, "label", gtk_string_list_get_string(item, 5), NULL);
        gtk_widget_set_halign (label, GTK_ALIGN_START);
    }

    gtk_widget_grab_focus(entry_quantidade);
}

static void limpar(GtkWidget *widget, gpointer user_data)
{
    GListStore *store = g_list_store_new(G_TYPE_OBJECT);

    gtk_no_selection_set_model(GTK_NO_SELECTION(no_selection_item), G_LIST_MODEL(store));

    gtk_editable_set_text(GTK_EDITABLE(entry_codigo), "");
    gtk_editable_set_text(GTK_EDITABLE(entry_quantidade), "");

    gtk_widget_grab_focus(entry_codigo);
}

static void entrada(GtkWidget *widget, gpointer user_data)
{
    float q = atof(gtk_editable_get_text(GTK_EDITABLE(entry_quantidade)));
    float quant = quantidade + q;
    char qtd[10];

    setlocale(LC_NUMERIC, "C");

    sprintf(qtd, "%f", quant);
    
    char *message = EntradaEstoque(iditem, qtd);

    message_info("Entrada para o Estoque", message, win_estoque);

    get_itens();
}

static void saida(GtkWidget *widget, gpointer user_data)
{
    setlocale(LC_NUMERIC, "C");
    
    float q = atof(gtk_editable_get_text(GTK_EDITABLE(entry_quantidade)));
    float quant;
    char qtd[10];

    if (quantidade == 0)
    {
        message_info("Saída do Estoque", "Saldo zerado no estoque.", win_estoque);
        return;
    }

    if (quantidade < q)
    {
        message_info("Saída do Estoque", "Saldo menor no estoque.", win_estoque);
        return;
    }

    quant = quantidade - q;

    sprintf(qtd, "%f", quant);
    
    char *message = SaidaEstoque(iditem, qtd);

    message_info("Saída do Estoque", message, win_estoque);

    get_itens();
}
