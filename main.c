#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>

// define the structure for a task node in the linked list
typedef struct TaskNode {
    char task_text[256];        
    gboolean is_completed;      
    gboolean is_today;          
    GtkWidget *ui_row;          
    struct TaskNode *next;    
} TaskNode;

// create a global pointer to the head of the linked list of tasks
TaskNode *task_list_head = NULL;

// create a global pointer to the GtkEntry widget for adding new tasks
GtkWidget *global_entry = NULL;


// add task button callback function
void on_add_task_triggered(GtkWidget *widget, gpointer user_data) {
    // user_data is expected to be a pointer to the GtkEntry widget where the user types the task
    GtkWidget *entry = GTK_WIDGET(user_data);

    // check if the text is empty, if it is, do nothing and return
    if (g_strcmp0(text, "") == 0) {
        return; 
    }

    // for debugging purposes, print the captured task to the console
    g_print("Entry text: %s\n", text);

    // empty the entry widget after capturing the text
    gtk_entry_set_text(GTK_ENTRY(global_entry), "");

}

// toolbar creation function
GtkWidget* create_toolbar(){
    GtkWidget *toolbar;
    GtkToolItem *add_button;
    GtkToolItem *delete_button;
    GtkToolItem *separator;
    GtkToolItem *spacer;

    // create a new toolbar
    toolbar = gtk_toolbar_new();
    gtk_toolbar_set_style(GTK_TOOLBAR(toolbar), GTK_TOOLBAR_ICONS);

    // create a spacer to push the buttons to the right
    spacer = gtk_separator_tool_item_new();
    gtk_separator_tool_item_set_draw(GTK_SEPARATOR_TOOL_ITEM(spacer), FALSE); 
    gtk_tool_item_set_expand(spacer, TRUE);
    gtk_toolbar_insert(GTK_TOOLBAR(toolbar), spacer, -1);

    // create the "Add" button with an icon and label
    GtkWidget *add_icon = gtk_image_new_from_icon_name("list-add-symbolic", GTK_ICON_SIZE_SMALL_TOOLBAR);
    add_button = gtk_tool_button_new(add_icon, "Add");
    gtk_toolbar_insert(GTK_TOOLBAR(toolbar), add_button, -1);

    // connect the "clicked" signal of the "Add" button to the on_add_task_triggered callback function
    g_signal_connect(add_button, "clicked", G_CALLBACK(on_add_task_triggered), NULL);

    // create a separator to visually separate the buttons
    separator = gtk_separator_tool_item_new();
    gtk_toolbar_insert(GTK_TOOLBAR(toolbar), separator, -1);

    // create the "Delete" button with an icon and label
    GtkWidget *delete_icon = gtk_image_new_from_icon_name("list-remove-symbolic", GTK_ICON_SIZE_SMALL_TOOLBAR);
    delete_button = gtk_tool_button_new(delete_icon, "Delete");
    gtk_toolbar_insert(GTK_TOOLBAR(toolbar), delete_button, -1);

    return  toolbar;
}


// sidebar creation function
GtkWidget* create_sidebar() {
    GtkWidget *sidebar;
    GtkWidget *label_title;
    GtkWidget *list_box;
    GtkWidget *row_all, *row_today, *row_done;

    // create a vertical box container for the sidebar
    sidebar = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_widget_set_size_request(sidebar, 150, -1); 
    
    // add a CSS class to the sidebar for styling
    gtk_style_context_add_class(gtk_widget_get_style_context(sidebar), "sidebar");

    // sidebar title
    label_title = gtk_label_new("NULL");
    gtk_box_pack_start(GTK_BOX(sidebar), label_title, FALSE, FALSE, 10);
    gtk_label_set_markup(GTK_LABEL(label_title), "<span size='large' weight='bold'>Categories</span>");

    // create a list box to hold the category options
    list_box = gtk_list_box_new();
    
    // add category options to the list box
    row_all = gtk_label_new(NULL);
    row_today = gtk_label_new(NULL);
    row_done = gtk_label_new(NULL);

    gtk_label_set_markup(GTK_LABEL(row_all), "<span size='large' weight='bold'>🏠 All</span>");
    gtk_label_set_markup(GTK_LABEL(row_today), "<span size='large' weight='bold'>📅 Today</span>");
    gtk_label_set_markup(GTK_LABEL(row_done), "<span size='large' weight='bold'>✅ Completed</span>");

    // align the text to the left
    gtk_label_set_xalign(GTK_LABEL(row_all), 0.0);
    gtk_label_set_xalign(GTK_LABEL(row_today), 0.0);
    gtk_label_set_xalign(GTK_LABEL(row_done), 0.0);

    // add the category options to the list box
    gtk_list_box_insert(GTK_LIST_BOX(list_box), row_all, -1);
    gtk_list_box_insert(GTK_LIST_BOX(list_box), row_today, -1);
    gtk_list_box_insert(GTK_LIST_BOX(list_box), row_done, -1);

    gtk_box_pack_start(GTK_BOX(sidebar), list_box, TRUE, TRUE, 0);

    return sidebar;
}


// main content area creation function
GtkWidget* create_main_content() {
    GtkWidget *vbox;
    GtkWidget *entry;
    GtkWidget *scrolled_window;
    GtkWidget *task_list;

    // create a vertical box container for the main content area
    vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(vbox), 10);

    // read the text from the entry widget
    const char *text = gtk_entry_get_text(GTK_ENTRY(global_entry));
    global_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(global_entry), "Add a new task...");
    gtk_box_pack_start(GTK_BOX(vbox), global_entry, FALSE, FALSE, 0);

    // connect the "activate" signal of the entry widget to the on_add_task_triggered callback function
    g_signal_connect(global_entry, "activate", G_CALLBACK(on_add_task_triggered), NULL);

    // create a scrolled window to hold the task list
    scrolled_window = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scrolled_window), GTK_POLICY_NEVER, GTK_POLICY_AUTOMATIC);
    gtk_box_pack_start(GTK_BOX(vbox), scrolled_window, TRUE, TRUE, 0);

    // create a list box to display the tasks
    task_list = gtk_list_box_new();
    gtk_container_add(GTK_CONTAINER(scrolled_window), task_list);

    return vbox;
}


// window creation function
void create_main_window() {
    GtkWidget *window;
    GtkWidget *vbox;
    GtkWidget *toolbar;
    GtkWidget *hbox;
    GtkWidget *sidebar;
    GtkWidget *main_content;

    // create a new top-level window
    window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "Todo List App");
    gtk_window_set_default_size(GTK_WINDOW(window), 800, 600);

    // create a vertical box container to hold the toolbar and the main content area
    vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_container_add(GTK_CONTAINER(window), vbox);

    //toolbar call function
    toolbar = create_toolbar();

    // pack the toolbar into the vertical box container
    gtk_box_pack_start(GTK_BOX(vbox), toolbar, FALSE, FALSE, 0);

    // create a horizontal box container to hold the sidebar and the main content area
    hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
    gtk_box_pack_start(GTK_BOX(vbox), hbox, TRUE, TRUE, 0);

    //sidebar call function
    sidebar = create_sidebar();

    // pack the sidebar into the horizontal box container
    gtk_box_pack_start(GTK_BOX(hbox), sidebar, FALSE, FALSE, 0);

    // main content call function
    main_content = create_main_content();

    // pack the main content area into the horizontal box container
    gtk_box_pack_start(GTK_BOX(hbox), main_content, TRUE, TRUE, 0);

    // link the destroy signal to the gtk_main_quit function to ensure the application exits when the window is closed
    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    // show the window
    gtk_widget_show_all(window);
}

// main function
int main(int argc, char *argv[]) {

    // GTK initialization 
    gtk_init(&argc, &argv);

    // call the function to create and show the main window
    create_main_window();

    // start the GTK main loop
    gtk_main();

    return 0;
}