#include <gtk/gtk.h>

static void activate (GtkApplication *app, gpointer user_data)
{
  GtkBuilder *builder = gtk_builder_new_from_file("builder.ui");
   
  GObject *window = gtk_builder_get_object(builder, "window");
  gtk_window_set_application(GTK_WINDOW(window), app);

  GtkBuilder *builderMenubar = gtk_builder_new_from_file("menubar.ui");
  GObject *menubar = gtk_builder_get_object(builderMenubar, "menubar");
  gtk_application_set_menubar(app, G_MENU_MODEL(menubar));
  gtk_application_window_set_show_menubar(GTK_APPLICATION_WINDOW(window), TRUE);

  g_object_unref(builder);
  g_object_unref(builderMenubar);
  gtk_window_present(GTK_WINDOW(window));
}

int main (int argc, char **argv)
{
  GtkApplication *app;
  int status;

  app = gtk_application_new("com.gershaveut.notepad", G_APPLICATION_DEFAULT_FLAGS);
  g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
  status = g_application_run(G_APPLICATION(app), argc, argv);
  g_object_unref(app);

  return status;
}
