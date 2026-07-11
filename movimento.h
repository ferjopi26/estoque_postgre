#ifndef MOVIMENTO_H
#define MOVIMENTO_H

#include <gtk/gtk.h>
#include <string.h>
#include <adwaita.h>

void init_movimento();
static void fechar(GtkWidget *widget, gpointer user_data);
static void icon_press(GtkEntry* self, GtkEntryIconPosition icon_pos, gpointer user_data);
static void day_selected (GtkCalendar* self, gpointer user_data);
static void set_date();
static char *format_date_time(GDateTime *date);
static void set_calendar_date(GtkWidget *widget, GtkCalendar *calendar);
static void get_movimento(char *dataini, char *datafin, const char *codigo);
static void on_btn_buscar_clicked(GtkWidget *widget, gpointer user_data);
static void column_setup_itens(GtkSignalListItemFactory* self, GObject* list_item, gpointer user_data);
static void column_bind_itens(GtkSignalListItemFactory* self, GtkListItem* list_item, gpointer user_data);
static void limpar(GtkWidget *widget, gpointer user_data);
static void print_movimento(GtkWidget *widget, gpointer user_data);

#endif
