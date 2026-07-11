#include "itens.h"
#include "classes.h"
#include "novo_item.h"
#include "edit_item.h"
#include "movimento.h"
#include "estoque.h"
#include "data_access.h"
#include "listagem_itens.h"

static AdwApplication *app;
static GtkBuilder *builder;
static GtkWidget *win_itens, *entry_codigo, *btn_buscar_item, *btn_novo_item, *btn_main_menu, *btn_limpar, *list_itens, *btn_print;
static GtkSingleSelection *single_selection_itens;
static GMenu *main_menu;
static GMenuItem *itm_novo_item, *itm_classes, *itm_movimento, *itm_estoque, *itm_sair, *itm_quit, *itm_listagem_itens, *itm_listagem_classes, *itm_listagem_movimento;

void init_itens(GApplication *application)
{
    GtkColumnViewColumn* column;
    app = ADW_APPLICATION(application);

    builder = gtk_builder_new();
    gtk_builder_add_from_file(builder, "itens.ui", NULL);

    win_itens = GTK_WIDGET(gtk_builder_get_object(builder, "win_itens"));
    gtk_window_set_application(GTK_WINDOW(win_itens), GTK_APPLICATION(application));
    g_signal_connect(win_itens, "move-focus", G_CALLBACK(get_itens), NULL);

    btn_buscar_item = GTK_WIDGET(gtk_builder_get_object(builder, "btn_buscar_item"));
    g_signal_connect(btn_buscar_item, "clicked", G_CALLBACK(get_item), NULL);

    btn_novo_item = GTK_WIDGET(gtk_builder_get_object(builder, "btn_novo_item"));
    g_signal_connect(btn_novo_item, "clicked", G_CALLBACK(novo_item), NULL);

    btn_main_menu = GTK_WIDGET(gtk_builder_get_object(builder, "btn_main_menu"));

    btn_limpar = GTK_WIDGET(gtk_builder_get_object(builder, "btn_limpar"));
    g_signal_connect(btn_limpar, "clicked", G_CALLBACK(limpar), NULL);

    btn_print = GTK_WIDGET(gtk_builder_get_object(builder, "btn_print"));
    g_signal_connect(btn_print, "clicked", G_CALLBACK(listagem_itens), NULL);

    entry_codigo = GTK_WIDGET(gtk_builder_get_object(builder, "entry_codigo"));
    g_signal_connect(entry_codigo, "activate", G_CALLBACK(get_item), NULL);

    list_itens = GTK_WIDGET(gtk_builder_get_object(builder, "list_itens"));
    g_signal_connect(list_itens, "activate", G_CALLBACK(get_selected_item), NULL);

    single_selection_itens = GTK_SINGLE_SELECTION(gtk_builder_get_object(builder, "single_selection_itens"));

    create_mainmenu();

    char *column_names[] = {"Id", "Código", "Nome", "Descrição", "Quantidade", "UN", "Classe"};

    GtkListItemFactory *factories[7];
    for ( int i = 0; i < 7; i++ )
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
    g_signal_connect( factories[6], "setup", G_CALLBACK( column_setup_itens ), NULL );
    g_signal_connect( factories[6], "bind", G_CALLBACK( column_bind_itens ), column_names[6] );

    for ( int i = 0; i < 7; i++ )
    {
		column = gtk_column_view_column_new( column_names[i], factories[i] );
		gtk_column_view_append_column( GTK_COLUMN_VIEW( list_itens), column );
	}

    get_itens();

    GtkCssProvider *cssProvider = gtk_css_provider_new();
    gtk_css_provider_load_from_path(cssProvider, "style.css");
    gtk_style_context_add_provider_for_display(gdk_display_get_default(), GTK_STYLE_PROVIDER(cssProvider), GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);

    gtk_window_present(GTK_WINDOW(win_itens));
}

static void create_mainmenu()
{
    static const GActionEntry entries[] = 
    {
        {"classes", classes},
        {"movimento", movimento},
        {"estoque", estoque},
        {"quit", quit}
    };

    main_menu = g_menu_new();
    
    g_action_map_add_action_entries(G_ACTION_MAP(app), entries, G_N_ELEMENTS(entries), app);

    GMenu *second_section = g_menu_new();

    itm_classes = g_menu_item_new("Classes", "app.classes");
    g_menu_append_item(second_section, itm_classes);
    g_object_unref(itm_classes);

    itm_movimento = g_menu_item_new("Movimento de Estoque", "app.movimento");
    g_menu_append_item(second_section, itm_movimento);
    g_object_unref(itm_movimento);
    
    g_menu_append_section(main_menu, NULL, G_MENU_MODEL(second_section));

    GMenu *third_section = g_menu_new();

    itm_estoque = g_menu_item_new("Estoque", "app.estoque");
    g_menu_append_item(third_section, itm_estoque);
    g_object_unref(itm_estoque);
    
    g_menu_append_section(main_menu, NULL, G_MENU_MODEL(third_section));

    GMenu *fourth_section = g_menu_new();

    itm_listagem_movimento = g_menu_item_new("Listagem de Movimento", "app.listagem_movimento");
    g_menu_append_item(fourth_section, itm_listagem_classes);
    g_object_unref(itm_listagem_classes);

    g_menu_append_section(main_menu, NULL, G_MENU_MODEL(fourth_section));

    GMenu *fifth_section = g_menu_new();

    itm_quit = g_menu_item_new("Sair", "app.quit");
    g_menu_append_item(fifth_section, itm_quit);
    g_object_unref(itm_quit);
    
    g_menu_append_section(main_menu, NULL, G_MENU_MODEL(fifth_section));

    gtk_menu_button_set_menu_model(GTK_MENU_BUTTON(btn_main_menu), G_MENU_MODEL(main_menu));
}

static void quit(GSimpleAction *action, GVariant *parameter, gpointer user_data)
{
    gtk_window_destroy(GTK_WINDOW(win_itens));
}

static void novo_item(GSimpleAction *action, GVariant *parameter, gpointer user_data)
{
    init_novo_item();
}

static void classes(GSimpleAction *action, GVariant *parameter, gpointer user_data)
{
    init_classes();
}

static void movimento(GSimpleAction *action, GVariant *parameter, gpointer user_data)
{
    init_movimento();
}

static void estoque(GSimpleAction *action, GVariant *parameter, gpointer user_data)
{
    init_estoque();
}

static void listagem_itens(GtkWidget *widget, gpointer user_data)
{
    GListModel *model = gtk_single_selection_get_model (single_selection_itens);
    guint n_items = g_list_model_get_n_items (G_LIST_MODEL(single_selection_itens));
    GSList *listitens = NULL;
    
    for (int i = 0; i < n_items; i++)
    {
        GtkStringList *list = g_list_model_get_item (G_LIST_MODEL(model), i);
        Item *item = (Item*)malloc(sizeof(Item));
        item->codigo = (char*)gtk_string_list_get_string (list, 1);
        item->nome = (char*)gtk_string_list_get_string (list, 2);
        item->descricao = (char*)gtk_string_list_get_string (list, 3);
        item->quantidade = (char*)gtk_string_list_get_string (list, 4);
        item->un = (char*)gtk_string_list_get_string (list, 5);
        item->classe = (char*)gtk_string_list_get_string (list, 6);
        
        listitens = g_slist_append (listitens, item);
        
    }


    init_listagem_itens(listitens);
}

void get_itens()
{
    GListStore *store = g_list_store_new(GTK_TYPE_STRING_LIST);

    store = GetItens();
    
    gtk_single_selection_set_model(GTK_SINGLE_SELECTION(single_selection_itens), G_LIST_MODEL(store));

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

static void get_item(GtkWidget *widget, gpointer user_data)
{
    const char *codigo = gtk_editable_get_text(GTK_EDITABLE(entry_codigo));
    GListStore *store = GetItem(codigo);

    gtk_single_selection_set_model(GTK_SINGLE_SELECTION(single_selection_itens), G_LIST_MODEL(store));
}

static void limpar(GtkWidget *widget, gpointer user_data)
{
    gtk_editable_set_text(GTK_EDITABLE(entry_codigo), "");
    gtk_widget_grab_focus(entry_codigo);
    get_itens();
}

static void get_selected_item(GtkWidget *widget, gpointer user_data)
{
    GtkStringList *item = gtk_single_selection_get_selected_item (single_selection_itens);
    init_edit_item(item);
}

/*
Para alterar campo serial:
SELECT pg_get_serial_sequence('your_table_name', 'your_column_name');
ALTER SEQUENCE your_sequence_name RESTART WITH <new_start_value>;

-- Example: automatically set the sequence to continue after the current maximum value
SELECT setval('your_sequence_name', (SELECT MAX(your_column_name) FROM your_table_name));
*/