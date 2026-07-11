#include "main.h"
#include "itens.h"

static AdwApplication *app;

int main (int argc, char **argv)
{
    app = adw_application_new ("org.gtk.estoque", 0);

    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);

    return g_application_run (G_APPLICATION (app), argc, argv);

}

static void activate (GApplication *app)
{
    init_itens(app);
}
