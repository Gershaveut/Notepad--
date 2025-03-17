#include <gtk/gtk.h>

static GtkWindow *app_window;

static GtkTextView *app_text_view;

static void on_open_responce(GObject *source, GAsyncResult *result, gpointer user_data)
{
  GFile *file = gtk_file_dialog_open_finish(GTK_FILE_DIALOG(source), result, NULL);

  if (file != NULL)
  {
    char *contents;
    gsize length;

    GtkTextBuffer *buffer = gtk_text_buffer_new(gtk_text_tag_table_new());

    g_file_load_contents(file, NULL, &contents, &length, NULL, NULL);
    gtk_text_buffer_set_text(buffer, contents, length);
    gtk_text_view_set_buffer(app_text_view, buffer);
  }
}

static void open_file()
{
  GtkFileDialog *file_dialog = gtk_file_dialog_new();

  gtk_file_dialog_open(file_dialog, app_window, NULL, on_open_responce, NULL); 
}

static void create_menubar(GtkApplication *app)
{
  GtkBuilder *builder_menu = gtk_builder_new_from_file("menubar.ui");
  GObject *menubar = gtk_builder_get_object(builder_menu, "menubar");
  gtk_application_set_menubar(app, G_MENU_MODEL(menubar));
  gtk_application_window_set_show_menubar(GTK_APPLICATION_WINDOW(app_window), TRUE);

  GSimpleActionGroup *actionGroup = g_simple_action_group_new();

  gtk_widget_insert_action_group(GTK_WIDGET(app_window), "app", G_ACTION_GROUP(actionGroup));

  GSimpleAction *open_action = g_simple_action_new("open", NULL);
  g_signal_connect(G_OBJECT(open_action), "activate", G_CALLBACK(open_file), app_window);
  g_action_map_add_action(G_ACTION_MAP(actionGroup), G_ACTION(open_action));

  g_object_unref(builder_menu);
}

static void activate(GtkApplication *app, gpointer user_data)
{
  GtkBuilder *builder = gtk_builder_new_from_file("builder.ui");
   
  app_window = GTK_WINDOW(gtk_builder_get_object(builder, "window"));
  app_text_view = GTK_TEXT_VIEW(gtk_builder_get_object(builder, "text_view"));

  gtk_window_set_application(app_window, app);

  create_menubar(app);

  g_object_unref(builder);
  gtk_window_present(app_window);
}

int main(int argc, char **argv)
{
  GtkApplication *app;
  int status;

  app = gtk_application_new("com.gershaveut.notepad", G_APPLICATION_DEFAULT_FLAGS);
  g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
  status = g_application_run(G_APPLICATION(app), argc, argv);
  g_object_unref(app);

  return status;
}
