#ifndef PRINT_MOVIMENTO_H
#define PRINT_MOVIMENTO_H

#include <gtk/gtk.h>
#include <string.h>
#include <adwaita.h>
#include <cairo-pdf.h>

#define A4_PAGE_WIDTH 842
#define A4_PAGE_HEIGHT 595
#define MARGIN_LEFT 10
#define MARGIN_RIGHT 10

void init_print_movimento(GSList *list);
static void fechar(GtkWidget *widget, gpointer user_data);
static void preview();
static void value_changed(GtkSpinButton* button, gpointer user_data);
static void draw_function(GtkDrawingArea *area, cairo_t *cr, int width, int height, gpointer data);
static void header(cairo_t *cr);
static void footer (cairo_t *cr);
static char *get_date();
static void body(cairo_t *cr, GSList *list);
static void imprimir (GtkWidget *widget, cairo_t *cr, gpointer user_data);
static void begin_print( GtkPrintOperation* po, GtkPrintContext* context, gpointer user_data);
static void draw_page (GtkPrintOperation *operation, GtkPrintContext *context, int page_nr, gpointer user_data);
static void on_save_response(GObject *source, GAsyncResult *result, gpointer data);
static void salvar(GtkWidget *widget, gpointer data);

#endif
