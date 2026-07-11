#include "print_movimento.h"
#include "data_access.h"
#include <linux/limits.h>
#include "message_dialog.h"

static GtkBuilder *builder;
static GtkWidget *win_print_mov, *btn_spin, *label_paginas, *btn_fechar, *btn_salvar, *btn_imprimir, *dwg;
static GSList *listmovimento = NULL;
static GtkAdjustment *adjust;
static int total_pages = 1, value, page=1, rowsPerPage = 30, indiceInicial, indiceFinal, fill = 1, total_rows;
static char Pg[100], *date;
static gchar *file_name;

void init_print_movimento(GSList *list)
{
    GSList *iterator = NULL;

    listmovimento = g_slist_copy (list);

    builder = gtk_builder_new();
    gtk_builder_add_from_file(builder, "print_movimento.ui", NULL);

    win_print_mov = GTK_WIDGET(gtk_builder_get_object(builder, "win_print_mov"));
    gtk_window_set_default_size(GTK_WINDOW(win_print_mov), 1123, 794);
    
    btn_spin = GTK_WIDGET(gtk_builder_get_object(builder, "btn_spin"));
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(btn_spin), 1.00);
    
    btn_fechar = GTK_WIDGET(gtk_builder_get_object(builder, "btn_fechar"));
    g_signal_connect(btn_fechar, "clicked", G_CALLBACK(fechar), NULL);

    btn_salvar = GTK_WIDGET(gtk_builder_get_object(builder, "btn_salvar"));
    g_signal_connect(btn_salvar, "clicked", G_CALLBACK(salvar), NULL);

    btn_imprimir = GTK_WIDGET(gtk_builder_get_object(builder, "btn_imprimir"));
    g_signal_connect(btn_imprimir, "clicked", G_CALLBACK(imprimir), NULL);

    label_paginas = GTK_WIDGET(gtk_builder_get_object(builder, "label_paginas"));

    dwg = GTK_WIDGET(gtk_builder_get_object(builder, "dwg"));
    gtk_drawing_area_set_content_width(GTK_DRAWING_AREA(dwg), 595);
    gtk_drawing_area_set_content_height(GTK_DRAWING_AREA(dwg), 842);
    gtk_drawing_area_set_draw_func(GTK_DRAWING_AREA(dwg), draw_function, NULL, NULL);
    
    adjust = gtk_adjustment_new(1, 1, total_pages, 1, 1, 0);
    gtk_spin_button_set_adjustment(GTK_SPIN_BUTTON(btn_spin), adjust);
    g_signal_connect(btn_spin, "value-changed", G_CALLBACK(value_changed), NULL);

    preview();

    gtk_window_present(GTK_WINDOW(win_print_mov));
}

static void fechar(GtkWidget *widget, gpointer user_data)
{
    gtk_window_destroy(GTK_WINDOW(win_print_mov));
}

static void preview()
{
    char paginas[100];

    total_rows = g_slist_length(listmovimento);
    total_pages = total_rows % rowsPerPage > 0 ? (total_rows / rowsPerPage) +1: total_rows / rowsPerPage;
    gtk_adjustment_set_upper(adjust, total_pages);

    sprintf(paginas, "de %d", total_pages);
    gtk_label_set_label(GTK_LABEL(label_paginas), paginas);

}

static void value_changed(GtkSpinButton* button, gpointer user_data)
{
    value = (int)gtk_adjustment_get_value(GTK_ADJUSTMENT(adjust)) - 1;
    page = value + 1;
    gtk_widget_queue_draw(dwg);
}

static void draw_function(GtkDrawingArea *area, cairo_t *cr, int width, int height, gpointer data)
{    
    int current_width = gtk_widget_get_width(GTK_WIDGET(area));
    int current_height = gtk_widget_get_height(GTK_WIDGET(area));

    double scale_width = ((current_width * 100.0) / A4_PAGE_WIDTH) / 100.0;
    double scale_height = ((current_height * 100.0) / A4_PAGE_HEIGHT) / 100.0;

    cairo_scale(cr, scale_width > scale_height ? scale_height : scale_width, scale_height > scale_width ? scale_width : scale_height);

    header(cr);
    footer(cr);
    body(cr, listmovimento);
}

static char *get_date()
{
    GDateTime *date;
    GTimeZone *time_zone;
    gint year, month, day, hour, minute;
    gdouble second;
    char *format_date;
    
    time_zone = g_time_zone_new_local();
    date = g_date_time_new_now(time_zone);

    format_date = g_date_time_format(date, "%d/%m/%Y %H:%M:%S");

    return format_date;
}

static void header(cairo_t *cr)
{
    PangoFontDescription *fd;
    PangoLayout *pl;
    int current_y = 20, width, height;
    char totalPages[100], indiceIni[100], indiceFin[100], nRows[100], nFields[100], Page[100];
    
    pl = pango_cairo_create_layout (cr);
    fd = pango_font_description_from_string ("Arial 15");
    pango_layout_set_font_description(pl, fd);

    pango_layout_set_wrap(pl, PANGO_WRAP_WORD);

    cairo_text_extents_t extends;
        
    pango_layout_set_text (pl, "Estoque - Movimento de Estoque", -1);
    pango_layout_set_width(pl, 530 * PANGO_SCALE);
    pango_layout_set_height(pl, 10 * PANGO_SCALE);
    cairo_move_to(cr, 10, 10);
    pango_cairo_show_layout (cr, pl);
    pango_layout_get_size (pl, &width, &height);

    current_y = 10 + height / PANGO_SCALE;
    fd = pango_font_description_from_string ("Arial 10");
    pango_layout_set_font_description(pl, fd);

    pango_layout_set_width(pl, 100 * PANGO_SCALE);
    pango_layout_set_text (pl, "Código", -1);
    cairo_move_to(cr, 10, current_y);
    pango_cairo_show_layout (cr, pl);

    pango_layout_set_width(pl, 50 * PANGO_SCALE);
    pango_layout_set_text (pl, "Nome", -1);
    cairo_move_to(cr, 100, current_y);
    pango_cairo_show_layout (cr, pl);

    pango_layout_set_width(pl, 250 * PANGO_SCALE);
    pango_layout_set_text (pl, "Descrição", -1);
    cairo_move_to(cr, 260, current_y);
    pango_cairo_show_layout (cr, pl);

    pango_layout_set_width(pl, 50 * PANGO_SCALE);
    pango_layout_set_text (pl, "Quantidade", -1);
    cairo_move_to(cr, 450, current_y);
    pango_cairo_show_layout (cr, pl);

    pango_layout_set_width(pl, 50 * PANGO_SCALE);
    pango_layout_set_text (pl, "Un", -1);
    cairo_move_to(cr, 520, current_y);
    pango_cairo_show_layout (cr, pl);

    pango_layout_set_width(pl, 50 * PANGO_SCALE);
    pango_layout_set_text (pl, "Data", -1);
    cairo_move_to(cr, 550, current_y);
    pango_cairo_show_layout (cr, pl);

    pango_layout_set_width(pl, 50 * PANGO_SCALE);
    pango_layout_set_text (pl, "Obs", -1);
    cairo_move_to(cr, 625, current_y);
    pango_cairo_show_layout (cr, pl);

    pango_layout_set_width(pl, 50 * PANGO_SCALE);
    pango_layout_set_text (pl, "Tipo", -1);
    cairo_move_to(cr, 780, current_y);
    pango_cairo_show_layout (cr, pl);

    cairo_move_to(cr , 10 , 60);
    cairo_set_line_width(cr, 1.5);
    cairo_line_to(cr, 820, 60);
    cairo_stroke(cr);
}

static void footer (cairo_t *cr)
{
    char *date = get_date();

    sprintf(Pg, "Página %d de %d", page, total_pages);
    
    PangoContext *pc;
    PangoFontDescription *fd;
    PangoLayout *pl, *layout;
    int width, height, current_y;
    char w[100], h[100];

    fd = pango_font_description_from_string ("Arial 8");
    pl = pango_cairo_create_layout (cr);

    pango_layout_set_font_description(pl, fd);
    pango_layout_set_wrap(pl, PANGO_WRAP_WORD);

    pango_layout_set_height(pl, 8 * PANGO_SCALE);

    cairo_move_to(cr, 10, 570);
    cairo_set_line_width(cr, 1.5);
    cairo_line_to(cr, 780, 570);
    cairo_stroke(cr);
    
    pango_layout_set_width(pl, 200 * PANGO_SCALE);
    pango_layout_set_text (pl, "Estoque", -1);
    cairo_move_to(cr, 20, 575);
    pango_cairo_show_layout (cr, pl);

    pango_layout_set_width(pl, 200 * PANGO_SCALE);
    pango_layout_set_text (pl, "Movimento de Estoque", -1);
    cairo_move_to(cr, 300, 575);
    pango_cairo_show_layout (cr, pl);

    pango_layout_set_width(pl, 200 * PANGO_SCALE);
    pango_layout_set_text (pl, date, -1);
    cairo_move_to(cr, 560, 575);
    pango_cairo_show_layout (cr, pl);

    pango_layout_set_width(pl, 200 * PANGO_SCALE);
    pango_layout_set_text (pl, Pg, -1);
    cairo_move_to(cr, 700, 575);
    pango_cairo_show_layout (cr, pl);
}

static void body(cairo_t *cr, GSList *list)
{
    PangoFontDescription *fd;
    PangoLayout *layout = pango_cairo_create_layout (cr);
    int current_y, current_x, w, h, current_text_height, current_text_height_temp, width=570, fill=1, total_height = 0, start_y;
    unsigned int list_length;
    cairo_text_extents_t extends;
    
    fd = pango_font_description_from_string ("Arial 10");
    pango_layout_set_font_description(layout, fd);
    pango_layout_set_wrap(layout, PANGO_WRAP_WORD_CHAR);

    pango_layout_get_size(layout, &w, &h);
    
    int total_rows = g_slist_length(list);
    
    int indiceInicial = (value*rowsPerPage);
    int indiceFinal = (((value+1)*rowsPerPage) - 1) > (total_rows - 1) ? (total_rows -1) : (((value+1)*rowsPerPage) -1);
    
    current_x = 10;
    current_y = 70;

    int max_height;

    for (int i = indiceInicial; i <= indiceFinal; i++)
    {
        max_height = 0;
        h = 0;
        
        pango_layout_set_width(layout, 90 * PANGO_SCALE);
        pango_layout_set_text(layout, ((Movimento*)g_slist_nth(list, i)->data)->codigo, -1);
        pango_layout_get_size(layout, NULL, &h);
        
        if (max_height < h)
        {
            max_height = h;
        }
        total_height += max_height;
        
        pango_layout_set_width(layout, 200 * PANGO_SCALE);
        pango_layout_set_text(layout, ((Movimento*)g_slist_nth(list, i)->data)->nome, -1);
        pango_layout_get_size(layout, NULL, &h);
        
        if (max_height < h)
        {
            max_height = h;
        }
        total_height += max_height;
        
        pango_layout_set_width(layout, 200 * PANGO_SCALE);
        pango_layout_set_text(layout, ((Movimento*)g_slist_nth(list, i)->data)->descricao, -1);
        pango_layout_get_size(layout, NULL, &h);
        
        if (max_height < h)
        {
            max_height = h;
        }
        total_height += max_height;
        
        pango_layout_set_width(layout, 70 * PANGO_SCALE);
        pango_layout_set_text(layout, ((Movimento*)g_slist_nth(list, i)->data)->quantidade, -1);
        pango_layout_get_size(layout, NULL, &h);
        
        if (max_height < h)
        {
            max_height = h;
        }
        total_height += max_height;
        
        pango_layout_set_width(layout, 25 * PANGO_SCALE);
        pango_layout_set_text(layout, ((Movimento*)g_slist_nth(list, i)->data)->un, -1);
        pango_layout_get_size(layout, NULL, &h);
        
        if (max_height < h)
        {
            max_height = h;
        }
        total_height += max_height;
        
        pango_layout_set_width(layout, 80 * PANGO_SCALE);
        pango_layout_set_text(layout, ((Movimento*)g_slist_nth(list, i)->data)->data, -1);
        pango_layout_get_size(layout, NULL, &h);
        
        if (max_height < h)
        {
            max_height = h;
        }
        total_height += max_height;
        
        pango_layout_set_width(layout, 160 * PANGO_SCALE);
        pango_layout_set_text(layout, ((Movimento*)g_slist_nth(list, i)->data)->obs, -1);
        pango_layout_get_size(layout, NULL, &h);
        
        if (max_height < h)
        {
            max_height = h;
        }
        total_height += max_height;
        
        pango_layout_set_width(layout, 40 * PANGO_SCALE);
        pango_layout_set_text(layout, ((Movimento*)g_slist_nth(list, i)->data)->tipo, -1);
        pango_layout_get_size(layout, NULL, &h);
        
        if (max_height < h)
        {
            max_height = h;
        }
        total_height += max_height;

        //codigo
        pango_layout_set_width (layout, 90 * PANGO_SCALE);
        pango_layout_set_text(layout, ((Movimento*)g_slist_nth(list, i)->data)->codigo, -1);
        pango_layout_get_size(layout, NULL, &current_text_height);
        cairo_set_source_rgb(cr, 0, 0, 0);
        cairo_rectangle(cr, 10, current_y, 90, max_height/PANGO_SCALE);
        cairo_stroke_preserve(cr);
        if (fill == 1) cairo_set_source_rgb(cr, 0.85, 0.85, 0.85);
        else cairo_set_source_rgb(cr, 1, 1, 1);
        cairo_fill(cr);
        cairo_set_source_rgb(cr, 0, 0, 0);
        cairo_text_extents(cr, ((Movimento*)g_slist_nth(list, i)->data)->movimento, &extends);
        cairo_move_to(cr, 15, current_y);
        pango_cairo_show_layout(cr, layout);
        pango_layout_get_size(layout, NULL, &current_text_height_temp);
        
        current_text_height = current_text_height > current_text_height_temp ? current_text_height : current_text_height_temp;

        //nome
        pango_layout_set_width (layout, 200 * PANGO_SCALE);
        pango_layout_set_text(layout, ((Movimento*)g_slist_nth(list, i)->data)->nome, -1);
        pango_layout_get_size(layout, NULL, &current_text_height);
        cairo_set_source_rgb(cr, 0, 0, 0);
        cairo_rectangle(cr, 100, current_y, 150, max_height/PANGO_SCALE);
        cairo_stroke_preserve(cr);
        if (fill == 1) cairo_set_source_rgb(cr, 0.85, 0.85, 0.85);
        else cairo_set_source_rgb(cr, 1, 1, 1);
        cairo_fill(cr);
        cairo_set_source_rgb(cr, 0, 0, 0);
        cairo_move_to(cr, 110, current_y);
        pango_cairo_show_layout(cr, layout);
        pango_layout_get_size(layout, NULL, &current_text_height_temp);

        current_text_height = current_text_height > current_text_height_temp ? current_text_height : current_text_height_temp;
        
        //descricao
        pango_layout_set_width (layout, 200 * PANGO_SCALE);
        pango_layout_set_text(layout, ((Movimento*)g_slist_nth(list, i)->data)->descricao, -1);
        pango_layout_get_size(layout, NULL, &current_text_height);
        cairo_set_source_rgb(cr, 0, 0, 0);
        cairo_rectangle(cr, 250, current_y, 200, max_height/PANGO_SCALE);
        cairo_stroke_preserve(cr);
        if (fill == 1) cairo_set_source_rgb(cr, 0.85, 0.85, 0.85);
        else cairo_set_source_rgb(cr, 1, 1, 1);
        cairo_fill(cr);
        cairo_set_source_rgb(cr, 0, 0, 0);
        cairo_move_to(cr, 260, current_y);
        pango_cairo_show_layout(cr, layout);
        pango_layout_get_size(layout, NULL, &current_text_height_temp);
        
        current_text_height = current_text_height > current_text_height_temp ? current_text_height : current_text_height_temp;

        //quantidade
        pango_layout_set_width (layout, 70 * PANGO_SCALE);
        pango_layout_set_text(layout, ((Movimento*)g_slist_nth(list, i)->data)->quantidade, -1);
        pango_layout_get_size(layout, NULL, &current_text_height);
        cairo_set_source_rgb(cr, 0, 0, 0);
        cairo_rectangle(cr, 450, current_y, 70, max_height/PANGO_SCALE);
        cairo_stroke_preserve(cr);
        if (fill == 1) cairo_set_source_rgb(cr, 0.85, 0.85, 0.85);
        else cairo_set_source_rgb(cr, 1, 1, 1);
        cairo_fill(cr);
        cairo_set_source_rgb(cr, 0, 0, 0);
        cairo_text_extents(cr, ((Movimento*)g_slist_nth(list, i)->data)->quantidade, &extends);
        cairo_move_to(cr, 510 - extends.width, current_y);
        pango_cairo_show_layout(cr, layout);
        pango_layout_get_size(layout, NULL, &current_text_height_temp);
        
        current_text_height = current_text_height > current_text_height_temp ? current_text_height : current_text_height_temp;

        //un
        pango_layout_set_width (layout, 25 * PANGO_SCALE);
        pango_layout_set_text(layout, ((Movimento*)g_slist_nth(list, i)->data)->un, -1);
        pango_layout_get_size(layout, NULL, &current_text_height);
        cairo_set_source_rgb(cr, 0, 0, 0);
        cairo_rectangle(cr, 520, current_y, 25, max_height/PANGO_SCALE);
        cairo_stroke_preserve(cr);
        if (fill == 1) cairo_set_source_rgb(cr, 0.85, 0.85, 0.85);
        else cairo_set_source_rgb(cr, 1, 1, 1);
        cairo_fill(cr);
        cairo_set_source_rgb(cr, 0, 0, 0);
        //cairo_text_extents(cr, ((Movimento*)g_slist_nth(list, i)->data)->quantidade, &extends);
        cairo_move_to(cr, 525, current_y);
        pango_cairo_show_layout(cr, layout);
        pango_layout_get_size(layout, NULL, &current_text_height_temp);
        
        current_text_height = current_text_height > current_text_height_temp ? current_text_height : current_text_height_temp;

        //data
        pango_layout_set_width (layout, 80 * PANGO_SCALE);
        pango_layout_set_text(layout, ((Movimento*)g_slist_nth(list, i)->data)->data, -1);
        pango_layout_get_size(layout, NULL, &current_text_height);
        cairo_set_source_rgb(cr, 0, 0, 0);
        cairo_rectangle(cr, 540, current_y, 120, max_height/PANGO_SCALE);
        cairo_stroke_preserve(cr);
        if (fill == 1) cairo_set_source_rgb(cr, 0.85, 0.85, 0.85);
        else cairo_set_source_rgb(cr, 1, 1, 1);
        cairo_fill(cr);
        cairo_set_source_rgb(cr, 0, 0, 0);
        cairo_text_extents(cr, ((Movimento*)g_slist_nth(list, i)->data)->quantidade, &extends);
        cairo_move_to(cr, 570 - extends.width, current_y);
        pango_cairo_show_layout(cr, layout);
        pango_layout_get_size(layout, NULL, &current_text_height_temp);
        
        current_text_height = current_text_height > current_text_height_temp ? current_text_height : current_text_height_temp;

        //obs
        pango_layout_set_width (layout, 160 * PANGO_SCALE);
        pango_layout_set_text(layout, ((Movimento*)g_slist_nth(list, i)->data)->obs, -1);
        pango_layout_get_size(layout, NULL, &current_text_height);
        cairo_set_source_rgb(cr, 0, 0, 0);
        cairo_rectangle(cr, 620, current_y, 160, max_height/PANGO_SCALE);
        cairo_stroke_preserve(cr);
        if (fill == 1) cairo_set_source_rgb(cr, 0.85, 0.85, 0.85);
        else cairo_set_source_rgb(cr, 1, 1, 1);
        cairo_fill(cr);
        cairo_set_source_rgb(cr, 0, 0, 0);
        cairo_move_to(cr, 625, current_y);
        pango_cairo_show_layout(cr, layout);
        pango_layout_get_size(layout, NULL, &current_text_height_temp);
        
        current_text_height = current_text_height > current_text_height_temp ? current_text_height : current_text_height_temp;

        //tipo
        pango_layout_set_width (layout, 40 * PANGO_SCALE);
        pango_layout_set_text(layout, ((Movimento*)g_slist_nth(list, i)->data)->tipo, -1);
        pango_layout_get_size(layout, NULL, &current_text_height);
        cairo_set_source_rgb(cr, 0, 0, 0);
        cairo_rectangle(cr, 780, current_y, 40, max_height/PANGO_SCALE);
        cairo_stroke_preserve(cr);
        if (fill == 1) cairo_set_source_rgb(cr, 0.85, 0.85, 0.85);
        else cairo_set_source_rgb(cr, 1, 1, 1);
        cairo_fill(cr);
        cairo_set_source_rgb(cr, 0, 0, 0);
        cairo_move_to(cr, 785, current_y);
        pango_cairo_show_layout(cr, layout);
        pango_layout_get_size(layout, NULL, &current_text_height_temp);
        
        current_text_height = current_text_height > current_text_height_temp ? current_text_height : current_text_height_temp;

        current_y += current_text_height / PANGO_SCALE;

        if (fill == 1) fill = 0;
        else fill = 1;
        
    }
}

static void imprimir (GtkWidget *widget, cairo_t *cr, gpointer user_data)
{
    GtkPrintOperation *po = gtk_print_operation_new();
    GtkPageSetup *setup = gtk_page_setup_new();
    GtkPaperSize *papersize = gtk_paper_size_new_custom(GTK_PAPER_NAME_A4, "A4", 842, 595, GTK_UNIT_POINTS);
    
    gtk_page_setup_set_paper_size(setup, papersize);
    gtk_page_setup_set_orientation(setup, GTK_PAGE_ORIENTATION_PORTRAIT);
    gtk_print_operation_set_job_name(po, "Relatório - Itens");
    gtk_print_operation_set_default_page_setup(po, setup);
    
    g_signal_connect(po, "begin-print", G_CALLBACK(begin_print), NULL);
    g_signal_connect(po, "draw-page", G_CALLBACK(draw_page), NULL);
    
    gtk_print_operation_run(po, GTK_PRINT_OPERATION_ACTION_PRINT_DIALOG, GTK_WINDOW(win_print_mov), NULL);
}

static void begin_print( GtkPrintOperation* po, GtkPrintContext* context, gpointer user_data)
{
    gtk_print_operation_set_n_pages(po, total_pages);//sem isso não renderiza a página
}

static void draw_page (GtkPrintOperation *operation, GtkPrintContext *context, int page_nr, gpointer user_data)
{
    int prev_value;
    cairo_t *cr;
    prev_value = value;
    value = page_nr;
    page = page_nr + 1;
    cr = gtk_print_context_get_cairo_context (context);
    
    header(cr);
    footer(cr);
    body(cr, listmovimento);
    
    value = prev_value;
}

static void salvar(GtkWidget *widget, gpointer data)
{
    gchar *dir = g_get_current_dir ();
    char out_file[PATH_MAX];

    sprintf(out_file, "%s/%s.pdf", dir, "Movimento de Estoque");
    printf("%s\n", out_file);
    GFile *output_document = g_file_new_for_path (out_file);

    GtkFileDialog *file_dialog = gtk_file_dialog_new ();
    gtk_file_dialog_set_modal (file_dialog, true);
    gtk_file_dialog_set_title (file_dialog, "Salvar Documento");
    gtk_file_dialog_set_initial_folder (file_dialog, g_file_new_for_path (dir));
    gtk_file_dialog_set_initial_file (file_dialog, output_document);
    gtk_file_dialog_save (file_dialog, GTK_WINDOW(win_print_mov), NULL, on_save_response, out_file);

    g_object_unref(file_dialog);
}

static void on_save_response(GObject *source, GAsyncResult *result, gpointer data)
{
    char *path = (char*)data;
    GtkFileDialog *dialog = GTK_FILE_DIALOG(source);
    GFile *file = NULL;
    GError *error = NULL;
    char *filename, message[100];
    cairo_t *cr;
    PangoLayout *layout;

    file = gtk_file_dialog_save_finish(dialog, result, &error);

    if (error) {
        g_printerr("Error saving file: %s\n", error->message);
        g_error_free(error);
        return;
    }

    if (file)
    {
        char *path = g_file_get_path(file);
        filename = g_file_get_basename(file);
        cairo_surface_t *surface = cairo_pdf_surface_create(filename, 842, 595);
        cairo_t *printcr = cairo_create(surface);
        cairo_set_source_rgb(printcr, 0, 0, 0);
        layout = pango_cairo_create_layout (printcr);

        int prev_value = value;

        for(int i = 0; i < total_pages; i++)
        {
            value = i;
            page = value + 1;
            header(printcr);
            footer(printcr);
            body(printcr, listmovimento);
            cairo_show_page(printcr);
        }

        value = prev_value;
        
        cairo_surface_destroy(surface);
        cairo_destroy(printcr);

        g_object_unref(file);

        sprintf(message, "Documento %s salvo em %s.", filename, path);
        message_info("Listsgem de Itens", message, win_print_mov);
    } else {
        g_print("Save operation cancelled.\n");
    }
}
