#include <gtk/gtk.h>
#include "song.h"
#include "gui.h"

GListStore *songList;

GtkWidget *createControlBar() {
    GtkWidget *bar = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 4);
    gtk_widget_set_vexpand(bar, FALSE);
    gtk_widget_add_css_class(bar, "control-bar");
    gtk_widget_set_margin_start(bar, 12);
    gtk_widget_set_margin_end(bar, 12);
    gtk_widget_set_margin_bottom(bar, 4);
    GtkWidget *barLayout = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);

    gtk_widget_set_valign(barLayout, GTK_ALIGN_CENTER);
    gtk_widget_set_halign(barLayout, GTK_ALIGN_CENTER);
    gtk_widget_set_hexpand(barLayout, TRUE);

    GtkWidget *backButton = gtk_button_new_with_label("<");
    GtkWidget *mediaButton = gtk_button_new_with_label("+");
    GtkWidget *forwardButton = gtk_button_new_with_label(">");

     gtk_box_append(GTK_BOX(bar), barLayout);
     gtk_box_append(GTK_BOX(barLayout), backButton);
     gtk_box_append(GTK_BOX(barLayout), mediaButton);
     gtk_box_append(GTK_BOX(barLayout), forwardButton);


    return bar;
}
GtkWidget *createContentPaned() {

    GtkWidget *paned = gtk_paned_new(GTK_ORIENTATION_HORIZONTAL);
        gtk_widget_set_vexpand(paned, TRUE);
        gtk_widget_set_hexpand(paned,TRUE);
        gtk_widget_set_margin_start(paned, 12);
        gtk_widget_set_margin_end(paned, 12);
        gtk_widget_set_margin_top(paned, 4);
        gtk_widget_set_margin_bottom(paned, 4);
        gtk_widget_add_css_class(paned, "content");
    return paned;

}
GtkWidget *createContentArea() {
    GtkWidget *paned = createContentPaned();

    GtkWidget *leftSide = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
        gtk_widget_set_hexpand(leftSide,TRUE);
        gtk_widget_add_css_class(leftSide, "side");

    GtkWidget *rightSide = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
        gtk_widget_set_hexpand(rightSide,TRUE);
        gtk_widget_add_css_class(rightSide, "side");

    gtk_paned_set_start_child(GTK_PANED(paned), leftSide);
    gtk_paned_set_end_child(GTK_PANED(paned), rightSide);

    return paned;
}
void buildGui() {
    songList = g_list_store_new(SONG_TYPE_OBJECT);

    GtkCssProvider *provider = gtk_css_provider_new();
        gtk_css_provider_load_from_path(provider, "style.css");
        gtk_style_context_add_provider_for_display(gdk_display_get_default(), GTK_STYLE_PROVIDER(provider), GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);

    GtkWidget *window = gtk_application_window_new(app);

    GtkWidget *layoutContainer = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
        gtk_widget_add_css_class(layoutContainer, "layout-container");

    GtkWidget *contentArea = createContentArea();

    GtkWidget *controlBar = createControlBar();
        gtk_box_append(GTK_BOX(layoutContainer), contentArea);
        gtk_box_append(GTK_BOX(layoutContainer), controlBar);
        gtk_window_set_child(GTK_WINDOW (window), layoutContainer);
        gtk_window_present(GTK_WINDOW (window));
}
