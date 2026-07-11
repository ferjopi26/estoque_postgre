#include "message_dialog.h"

AdwDialog *dialog;
GtkWidget *parent_window;

void message_info(char *title, char *message, GtkWidget *parent)
{
    parent_window = parent;

    dialog = adw_alert_dialog_new (title, NULL);

    adw_alert_dialog_format_body (ADW_ALERT_DIALOG (dialog), message);

    adw_alert_dialog_add_responses (ADW_ALERT_DIALOG (dialog), "close",  ("_Fechar"), NULL);

    adw_alert_dialog_set_response_appearance (ADW_ALERT_DIALOG (dialog), "close", ADW_RESPONSE_SUGGESTED);

    adw_alert_dialog_set_default_response (ADW_ALERT_DIALOG (dialog), "close");
    adw_alert_dialog_set_close_response (ADW_ALERT_DIALOG (dialog), "close");

    g_signal_connect (dialog, "response", G_CALLBACK (response_close_cb), dialog);

    adw_dialog_present (dialog, parent);

}

static void response_close_cb(AdwMessageDialog* self, gchar* response, gpointer user_data)
{
    adw_dialog_close (dialog);
    //gtk_window_destroy(GTK_WINDOW(parent_window));
}


void message_alert(char *title, char *message, GtkWidget *parent, CallbackFunction callback)
{
    dialog = adw_alert_dialog_new (title, NULL);

    adw_alert_dialog_format_body (ADW_ALERT_DIALOG (dialog), message);

    adw_alert_dialog_add_responses (ADW_ALERT_DIALOG (dialog), "cancel",  ("_Cancelar"), "ok", ("_Ok"), NULL);

    adw_alert_dialog_set_response_appearance (ADW_ALERT_DIALOG (dialog), "ok", ADW_RESPONSE_DESTRUCTIVE);
    adw_alert_dialog_set_response_appearance (ADW_ALERT_DIALOG (dialog), "cancel", ADW_RESPONSE_SUGGESTED);

    adw_alert_dialog_set_default_response (ADW_ALERT_DIALOG (dialog), "cancel");
    adw_alert_dialog_set_close_response (ADW_ALERT_DIALOG (dialog), "cancel");

    adw_alert_dialog_choose (ADW_ALERT_DIALOG (dialog), NULL, NULL, (GAsyncReadyCallback) dialog_response, callback);
}

static void dialog_response (AdwAlertDialog *dialog, GAsyncResult *result, CallbackFunction callback)
{
    const char *response = adw_alert_dialog_choose_finish (dialog, result);
    
    if (strcmp("ok", response) == 0)
    {
        callback();
    }

}

/*
#include <stdio.h>

// 1. Define the function pointer type
typedef void (*CallbackFunction)(int data);

// 3. Define the actual callback function
void myCallback(int data) {
    printf("Inside the callback function. Received data: %d\n", data);
}

// 2. Define the function that accepts the callback
void performAction(CallbackFunction callback, int value) {
    printf("Action performed. Now calling the callback with doubled value...\n");
    // Execute the callback function
    callback(value * 2);
}

// 4. Call the main function, passing the callback
int main() {
    int initialValue = 5;
    // Pass the name of the function as the argument
    performAction(myCallback, initialValue);
    return 0;
}

*/