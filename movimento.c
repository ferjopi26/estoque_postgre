#include "movimento.h"
#include "print_movimento.h"
#include "data_access.h"

static GtkBuilder *builder;
static GtkWidget *win_movimento, *entry_dataini, *entry_datafin, *entry_codigo, *btn_buscar, *btn_print, *btn_fechar, *btn_limpar, *list_movimento, *pp_dataini, 
*pp_datafin, *calendar_dataini, *calendar_datafin;
static GtkNoSelection *no_selection_movimento;

void init_movimento()
{
    GtkColumnViewColumn* column;
    
    GdkTexture *icon = gdk_texture_new_from_filename("calendar-alt-svgrepo-com.svg", NULL);

    builder = gtk_builder_new();
    gtk_builder_add_from_file(builder, "movimento.ui", NULL);

    list_movimento = GTK_WIDGET(gtk_builder_get_object(builder, "list_movimento"));

    no_selection_movimento = GTK_NO_SELECTION(gtk_builder_get_object(builder, "no_selection_movimento"));

    win_movimento = GTK_WIDGET(gtk_builder_get_object(builder, "win_movimento"));

    calendar_dataini = gtk_calendar_new();
    entry_dataini = GTK_WIDGET(gtk_builder_get_object(builder, "entry_dataini"));
    g_object_set(entry_dataini, "secondary-icon-paintable", GDK_PAINTABLE(icon), NULL);
    g_signal_connect(entry_dataini, "activate", G_CALLBACK(set_calendar_date), calendar_dataini);
    
    pp_dataini = gtk_popover_new();
    gtk_popover_set_has_arrow(GTK_POPOVER(pp_dataini), FALSE);
    
    gtk_popover_set_child(GTK_POPOVER(pp_dataini), calendar_dataini);
    gtk_widget_set_parent(pp_dataini, entry_dataini);

    g_signal_connect(entry_dataini, "icon-press", G_CALLBACK(icon_press), pp_dataini);
    g_signal_connect(calendar_dataini, "day-selected", G_CALLBACK(day_selected), "calendar_dataini");
    g_signal_connect(calendar_dataini, "next-month", G_CALLBACK(day_selected), "calendar_dataini");
    g_signal_connect(calendar_dataini, "next-year", G_CALLBACK(day_selected), "calendar_dataini");
    g_signal_connect(calendar_dataini, "prev-month", G_CALLBACK(day_selected), "calendar_dataini");
    g_signal_connect(calendar_dataini, "prev-year", G_CALLBACK(day_selected), "calendar_dataini");

    calendar_datafin = gtk_calendar_new();
    entry_datafin = GTK_WIDGET(gtk_builder_get_object(builder, "entry_datafin"));
    g_object_set(entry_datafin, "secondary-icon-paintable", GDK_PAINTABLE(icon), NULL);
    g_signal_connect(entry_datafin, "activate", G_CALLBACK(set_calendar_date), calendar_datafin);
    
    pp_datafin = gtk_popover_new();
    gtk_popover_set_has_arrow(GTK_POPOVER(pp_datafin), FALSE);
    gtk_popover_set_child(GTK_POPOVER(pp_datafin), calendar_datafin);
    gtk_widget_set_parent(pp_datafin, entry_datafin);

    g_signal_connect(entry_datafin, "icon-press", G_CALLBACK(icon_press), pp_datafin);
    g_signal_connect(calendar_datafin, "day-selected", G_CALLBACK(day_selected), "calendar_datafin");
    g_signal_connect(calendar_datafin, "next-month", G_CALLBACK(day_selected), "calendar_datafin");
    g_signal_connect(calendar_datafin, "next-year", G_CALLBACK(day_selected), "calendar_datafin");
    g_signal_connect(calendar_datafin, "prev-month", G_CALLBACK(day_selected), "calendar_datafin");
    g_signal_connect(calendar_datafin, "prev-year", G_CALLBACK(day_selected), "calendar_datafin");

    set_date();

    entry_codigo = GTK_WIDGET(gtk_builder_get_object(builder, "entry_codigo"));
    g_signal_connect(entry_codigo, "activate", G_CALLBACK(on_btn_buscar_clicked), NULL);

    btn_fechar = GTK_WIDGET(gtk_builder_get_object(builder, "btn_fechar"));
    g_signal_connect(btn_fechar, "clicked", G_CALLBACK(fechar), NULL);

    btn_buscar = GTK_WIDGET(gtk_builder_get_object(builder, "btn_buscar"));
    g_signal_connect(btn_buscar, "clicked", G_CALLBACK(on_btn_buscar_clicked), NULL);

    btn_limpar = GTK_WIDGET(gtk_builder_get_object(builder, "btn_limpar"));
    g_signal_connect(btn_limpar, "clicked", G_CALLBACK(limpar), NULL);

    btn_print = GTK_WIDGET(gtk_builder_get_object(builder, "btn_print"));
    g_signal_connect(btn_print, "clicked", G_CALLBACK(print_movimento), NULL);

    char *column_names[] = {"IdMov", "IdItem", "Código", "Nome", "Descrição", "Quantidade", "UN", "Data", "Obs", "Tipo"};

    GtkListItemFactory *factories[10];
    for ( int i = 0; i < 10; i++ )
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
    g_signal_connect( factories[7], "setup", G_CALLBACK( column_setup_itens ), NULL );
    g_signal_connect( factories[7], "bind", G_CALLBACK( column_bind_itens ), column_names[7] );
    g_signal_connect( factories[8], "setup", G_CALLBACK( column_setup_itens ), NULL );
    g_signal_connect( factories[8], "bind", G_CALLBACK( column_bind_itens ), column_names[8] );
    g_signal_connect( factories[9], "setup", G_CALLBACK( column_setup_itens ), NULL );
    g_signal_connect( factories[9], "bind", G_CALLBACK( column_bind_itens ), column_names[9] );

    for ( int i = 0; i < 10; i++ )
    {
		column = gtk_column_view_column_new( column_names[i], factories[i] );
		gtk_column_view_append_column( GTK_COLUMN_VIEW( list_movimento), column );
	}

    gtk_window_present(GTK_WINDOW(win_movimento));
}

static void icon_press(GtkEntry* self, GtkEntryIconPosition icon_pos, gpointer user_data)
{
    gtk_popover_popup(GTK_POPOVER(user_data));
}

static void set_date()
{
    GDateTime *date, *added_date;
    GTimeZone *time_zone;
    gint year, month, day;
    char *inidate, *findate, data[100];

    time_zone = g_time_zone_new_local();
    date = g_date_time_new_now(time_zone);

    year = g_date_time_get_year(date);
    month = g_date_time_get_month(date);
    day = g_date_time_get_day_of_month(date);

    date = g_date_time_new(time_zone, year, month, 1, 0, 0, 0);
    gtk_calendar_set_date(GTK_CALENDAR(calendar_dataini), date);
    inidate = format_date_time(date);
    gtk_editable_set_text(GTK_EDITABLE(entry_dataini), inidate);
    
    added_date = g_date_time_add_months(date, 1);
    added_date = g_date_time_add_days(added_date, -1);
    gtk_calendar_set_date(GTK_CALENDAR(calendar_datafin), added_date);

    year = g_date_time_get_year(added_date);
    month = g_date_time_get_month(added_date);
    day = g_date_time_get_day_of_month(added_date);
    findate = format_date_time(added_date);
    gtk_editable_set_text(GTK_EDITABLE(entry_datafin), findate);
    
    g_date_time_unref(date);
    g_date_time_unref(added_date);

}

static char *format_date_time(GDateTime *date)
{
    char *format_date;
    format_date = g_date_time_format(date, "%d/%m/%Y");
    return format_date;
}

static void day_selected (GtkCalendar* self, gpointer user_data)
{
    char *format_date, *calendar_name, *dataini, *datafin;
    const char *codigo;
    GDateTime *date = NULL;
    GListStore *store = g_list_store_new(G_TYPE_OBJECT);
    GtkStringList * itens;

    calendar_name = (char*)user_data;
    codigo = gtk_editable_get_text(GTK_EDITABLE(entry_codigo));

    if (strcmp(calendar_name, "calendar_dataini") == 0)
    {
        date = gtk_calendar_get_date (GTK_CALENDAR(calendar_dataini));
        format_date = g_date_time_format(date, "%d/%m/%Y");
        gtk_editable_set_text(GTK_EDITABLE(entry_dataini), format_date);
        gtk_popover_popdown(GTK_POPOVER(pp_dataini));
    }
    else
    {
        date = gtk_calendar_get_date (GTK_CALENDAR(calendar_datafin));
        format_date = g_date_time_format(date, "%d/%m/%Y");
        gtk_editable_set_text(GTK_EDITABLE(entry_datafin), format_date);
        gtk_popover_popdown(GTK_POPOVER(pp_datafin));
    }

    date = gtk_calendar_get_date (GTK_CALENDAR(calendar_dataini));
    dataini = g_date_time_format(date, "%Y-%m-%d");

    date = gtk_calendar_get_date (GTK_CALENDAR(calendar_datafin));
    datafin = g_date_time_format(date, "%Y-%m-%d");
    
    if (codigo != NULL) 
        get_movimento(dataini, datafin, codigo);

    else get_movimento(dataini, datafin, "");
}

static void set_calendar_date(GtkWidget *widget, GtkCalendar *calendar)
{
    GDateTime *date;
    GTimeZone *time_zone;

    time_zone = g_time_zone_new_local();

    const char *data = gtk_editable_get_text(GTK_EDITABLE(widget));
    char dia[3], mes[3], ano[5];
    memcpy(dia, data, 2);
    dia[2]=0;
    memcpy(mes, data+3, 2);
    mes[2]=0;
    memcpy(ano, data+6, 4);
    ano[4]=0;

    date = g_date_time_new (time_zone, atoi(ano), atoi(mes), atoi(dia), 0, 0, 0);

    gtk_calendar_set_date (calendar, date);

    g_time_zone_unref(time_zone);
}

static void on_btn_buscar_clicked(GtkWidget *widget, gpointer user_data)
{
    char *format_date, *calendar_name, *dataini, *datafin;
    const char *codigo;
    GDateTime *date = NULL;

    GListStore *store = g_list_store_new(G_TYPE_OBJECT);

    date = gtk_calendar_get_date (GTK_CALENDAR(calendar_dataini));
    dataini = g_date_time_format(date, "%Y-%m-%d");

    date = gtk_calendar_get_date (GTK_CALENDAR(calendar_datafin));
    datafin = g_date_time_format(date, "%Y-%m-%d");

    codigo = gtk_editable_get_text(GTK_EDITABLE(entry_codigo));

    get_movimento(dataini, datafin, codigo);
}

static void get_movimento(char *dataini, char *datafin, const char *codigo)
{
    GListStore *store = g_list_store_new(G_TYPE_OBJECT);

    store = GetMovimento(dataini, datafin, codigo);
    
    gtk_no_selection_set_model(GTK_NO_SELECTION(no_selection_movimento), G_LIST_MODEL(store));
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

    if (strcmp(column_name, "IdMov") == 0)
    {
        label = gtk_list_item_get_child(list_item);
        gtk_label_set_text(GTK_LABEL(label), gtk_string_list_get_string(item, 0));
        gtk_widget_set_halign (label, GTK_ALIGN_END);
    }

    if (strcmp(column_name, "IdItem") == 0)
    {
        label = gtk_list_item_get_child(list_item);
        gtk_label_set_text(GTK_LABEL(label), gtk_string_list_get_string(item, 1));
        gtk_widget_set_halign (label, GTK_ALIGN_END);
    }

    if (strcmp(column_name, "Código") == 0)
    {
        label = gtk_list_item_get_child(list_item);
        gtk_label_set_text(GTK_LABEL(label), gtk_string_list_get_string(item, 2));
        gtk_widget_set_halign (label, GTK_ALIGN_END);
    }

    if (strcmp(column_name, "Nome") == 0)
    {
        label = gtk_list_item_get_child(list_item);
        g_object_set(label, "label", gtk_string_list_get_string(item, 3), NULL);
        gtk_widget_set_halign (label, GTK_ALIGN_START);
    }

    if (strcmp(column_name, "Descrição") == 0)
    {
        label = gtk_list_item_get_child(list_item);
        g_object_set(label, "label", gtk_string_list_get_string(item, 4), NULL);
        gtk_widget_set_halign (label, GTK_ALIGN_START);
    }


    if (strcmp(column_name, "Quantidade") == 0)
    {
        label = gtk_list_item_get_child(list_item);
        g_object_set(label, "label", gtk_string_list_get_string(item, 5), NULL);
        gtk_widget_set_halign (label, GTK_ALIGN_END);
    }

    if (strcmp(column_name, "UN") == 0)
    {
        label = gtk_list_item_get_child(list_item);
        g_object_set(label, "label", gtk_string_list_get_string(item, 6), NULL);
        gtk_widget_set_halign (label, GTK_ALIGN_START);
    }

    if (strcmp(column_name, "Data") == 0)
    {
        label = gtk_list_item_get_child(list_item);
        g_object_set(label, "label", gtk_string_list_get_string(item, 7), NULL);
        gtk_widget_set_halign (label, GTK_ALIGN_START);
    }

    if (strcmp(column_name, "Obs") == 0)
    {
        label = gtk_list_item_get_child(list_item);
        g_object_set(label, "label", gtk_string_list_get_string(item, 8), NULL);
        gtk_widget_set_halign (label, GTK_ALIGN_START);
    }

    if (strcmp(column_name, "Tipo") == 0)
    {
        label = gtk_list_item_get_child(list_item);
        g_object_set(label, "label", gtk_string_list_get_string(item, 9), NULL);
        gtk_widget_set_halign (label, GTK_ALIGN_START);
    }
}

static void fechar(GtkWidget *widget, gpointer user_data)
{
    gtk_window_destroy(GTK_WINDOW(win_movimento));
}

static void limpar(GtkWidget *widget, gpointer user_data)
{
    gtk_editable_set_text(GTK_EDITABLE(entry_codigo), "");
    gtk_widget_grab_focus(entry_codigo);
}

static void print_movimento(GtkWidget *widget, gpointer user_data)
{
    GListModel *model = gtk_no_selection_get_model (no_selection_movimento);
    guint n_items = g_list_model_get_n_items (G_LIST_MODEL(no_selection_movimento));
    GSList *listmovimento = NULL;
    
    for (int i = 0; i < n_items; i++)
    {
        GtkStringList *list = g_list_model_get_item (G_LIST_MODEL(model), i);
        Movimento *movimento = (Movimento*)malloc(sizeof(Movimento));
        movimento->movimento = (char*)gtk_string_list_get_string (list, 0);
        movimento->item = (char*)gtk_string_list_get_string (list, 1);
        movimento->codigo = (char*)gtk_string_list_get_string (list, 2);
        movimento->nome = (char*)gtk_string_list_get_string (list, 3);
        movimento->descricao = (char*)gtk_string_list_get_string (list, 4);
        movimento->quantidade = (char*)gtk_string_list_get_string (list, 5);
        movimento->un = (char*)gtk_string_list_get_string (list, 6);
        movimento->data = (char*)gtk_string_list_get_string (list, 7);
        movimento->obs = (char*)gtk_string_list_get_string (list, 8);
        movimento->tipo = (char*)gtk_string_list_get_string (list, 9);

        listmovimento = g_slist_append (listmovimento, movimento);
        
    }

    init_print_movimento(listmovimento);
}
