#include <gtk/gtk.h>
#include "translit.h"
#include "spellchecker.h"
#include "dict.h"

typedef struct {
    GtkWidget *input, *output, *errors, *status;
    GtkWidget *chk_harakat, *chk_spell;
    TransDict trans_dict;
    SpellDict spell_dict;
    TranslitCtx ctx;
} App;

static void on_transliterate(GtkButton *btn, gpointer user_data) {
    (void)btn;
    App *app = user_data;

    GtkTextBuffer *in_buf = gtk_text_view_get_buffer(GTK_TEXT_VIEW(app->input));
    GtkTextIter s, e;
    gtk_text_buffer_get_bounds(in_buf, &s, &e);
    char *text = gtk_text_buffer_get_text(in_buf, &s, &e, FALSE);

    int err_count = 0;
    GString *errbuf = g_string_new(NULL);
    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(app->chk_spell))) {
        SpellResult sr = spell_check(text, &app->spell_dict);
        err_count = sr.count;
        for (int i = 0; i < sr.count; i++) {
            SpellError *er = &sr.errors[i];
            g_string_append_printf(errbuf, "%s — ", er->word);
            if (er->nsugg > 0) {
                g_string_append(errbuf, "варианты: ");
                for (int j = 0; j < er->nsugg; j++) {
                    if (j) g_string_append(errbuf, ", ");
                    g_string_append(errbuf, er->suggestions[j]);
                }
            } else {
                g_string_append(errbuf, "не найдено в словаре");
            }
            g_string_append(errbuf, "\n");
        }
        spell_result_free(&sr);
    }

    app->ctx.add_harakat =
        gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(app->chk_harakat));
    char *result = transliterate_text(text, &app->ctx);

    GtkTextBuffer *out_buf = gtk_text_view_get_buffer(GTK_TEXT_VIEW(app->output));
    gtk_text_buffer_set_text(out_buf, result ? result : "", -1);

    GtkTextBuffer *err_out = gtk_text_view_get_buffer(GTK_TEXT_VIEW(app->errors));
    gtk_text_buffer_set_text(err_out, errbuf->str, -1);

    char *status = g_strdup_printf(
        "Готово. Орфография: %d ошибок.", err_count);
    gtk_label_set_text(GTK_LABEL(app->status), status);
    g_free(status);

    g_free(result);
    g_free(text);
    g_string_free(errbuf, TRUE);
}

static void on_copy(GtkButton *btn, gpointer user_data) {
    (void)btn;
    App *app = user_data;
    GtkTextBuffer *buf = gtk_text_view_get_buffer(GTK_TEXT_VIEW(app->output));
    GtkTextIter s, e;
    gtk_text_buffer_get_bounds(buf, &s, &e);
    char *text = gtk_text_buffer_get_text(buf, &s, &e, FALSE);
    gtk_clipboard_set_text(gtk_clipboard_get(GDK_SELECTION_CLIPBOARD), text, -1);
    g_free(text);
    gtk_label_set_text(GTK_LABEL(app->status), "Скопировано в буфер обмена");
}

static void on_destroy(GtkWidget *w, gpointer user_data) {
    (void)w;
    App *app = user_data;
    trans_dict_free(&app->trans_dict);
    spell_dict_free(&app->spell_dict);
    gtk_main_quit();
}

static GtkWidget *build_ui(App *app) {
    GtkWidget *win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(win), "Иске Имля Converter");
    gtk_window_set_default_size(GTK_WINDOW(win), 860, 720);
    g_signal_connect(win, "destroy", G_CALLBACK(on_destroy), app);

    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 6);
    gtk_container_set_border_width(GTK_CONTAINER(vbox), 10);
    gtk_container_add(GTK_CONTAINER(win), vbox);

    /* Input */
    GtkWidget *lbl_in = gtk_label_new("Кириллица (татарский)");
    gtk_widget_set_halign(lbl_in, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(vbox), lbl_in, FALSE, FALSE, 0);

    app->input = gtk_text_view_new();
    gtk_text_view_set_wrap_mode(GTK_TEXT_VIEW(app->input), GTK_WRAP_WORD_CHAR);
    gtk_widget_set_size_request(app->input, -1, 120);
    GtkWidget *scr_in = gtk_scrolled_window_new(NULL, NULL);
    gtk_container_add(GTK_CONTAINER(scr_in), app->input);
    gtk_box_pack_start(GTK_BOX(vbox), scr_in, TRUE, TRUE, 0);

    /* Options row */
    GtkWidget *hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    app->chk_harakat = gtk_check_button_new_with_label("Добавлять огласовки");
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(app->chk_harakat), TRUE);
    gtk_box_pack_start(GTK_BOX(hbox), app->chk_harakat, FALSE, FALSE, 0);

    app->chk_spell = gtk_check_button_new_with_label("Проверять орфографию");
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(app->chk_spell), TRUE);
    gtk_box_pack_start(GTK_BOX(hbox), app->chk_spell, FALSE, FALSE, 0);

    GtkWidget *btn_run = gtk_button_new_with_label("Транслитерировать");
    g_signal_connect(btn_run, "clicked", G_CALLBACK(on_transliterate), app);
    gtk_box_pack_end(GTK_BOX(hbox), btn_run, FALSE, FALSE, 0);

    GtkWidget *btn_copy = gtk_button_new_with_label("Копировать");
    g_signal_connect(btn_copy, "clicked", G_CALLBACK(on_copy), app);
    gtk_box_pack_end(GTK_BOX(hbox), btn_copy, FALSE, FALSE, 0);

    gtk_box_pack_start(GTK_BOX(vbox), hbox, FALSE, FALSE, 0);

    /* Output */
    GtkWidget *lbl_out = gtk_label_new("Иске Имля");
    gtk_widget_set_halign(lbl_out, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(vbox), lbl_out, FALSE, FALSE, 0);

    app->output = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(app->output), FALSE);
    gtk_text_view_set_wrap_mode(GTK_TEXT_VIEW(app->output), GTK_WRAP_WORD_CHAR);
    gtk_widget_set_direction(app->output, GTK_TEXT_DIR_RTL);
    gtk_widget_set_name(app->output, "out_view");
    GtkWidget *scr_out = gtk_scrolled_window_new(NULL, NULL);
    gtk_widget_set_size_request(scr_out, -1, 140);
    gtk_container_add(GTK_CONTAINER(scr_out), app->output);
    gtk_box_pack_start(GTK_BOX(vbox), scr_out, TRUE, TRUE, 0);

    /* Errors */
    GtkWidget *lbl_err = gtk_label_new("Орфографические ошибки");
    gtk_widget_set_halign(lbl_err, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(vbox), lbl_err, FALSE, FALSE, 0);

    app->errors = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(app->errors), FALSE);
    gtk_text_view_set_wrap_mode(GTK_TEXT_VIEW(app->errors), GTK_WRAP_WORD_CHAR);
    GtkWidget *scr_err = gtk_scrolled_window_new(NULL, NULL);
    gtk_widget_set_size_request(scr_err, -1, 100);
    gtk_container_add(GTK_CONTAINER(scr_err), app->errors);
    gtk_box_pack_start(GTK_BOX(vbox), scr_err, FALSE, FALSE, 0);

    /* Status */
    app->status = gtk_label_new("Готово");
    gtk_widget_set_halign(app->status, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(vbox), app->status, FALSE, FALSE, 0);

    /* Arabic font via CSS */
    GtkCssProvider *css = gtk_css_provider_new();
    const char *css_data =
        "textview#out_view {"
        "  font-family: 'Noto Naskh Arabic', 'Amiri',"
        "    'Scheherazade New', 'Traditional Arabic', serif;"
        "  font-size: 18pt;"
        "}";
    gtk_css_provider_load_from_data(css, css_data, -1, NULL);
    gtk_style_context_add_provider_for_screen(
        gdk_screen_get_default(),
        GTK_STYLE_PROVIDER(css),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    g_object_unref(css);

    return win;
}

int main(int argc, char *argv[]) {
    gtk_init(&argc, &argv);

    App app = {0};
    if (trans_dict_load("data/dict.csv", &app.trans_dict) != 0)
        g_printerr("Warning: data/dict.csv not found\n");
    if (spell_dict_load("data/spell_dict.csv", &app.spell_dict) != 0)
        g_printerr("Warning: data/spell_dict.csv not found\n");
    app.ctx.trans_dict = &app.trans_dict;
    app.ctx.add_harakat = 1;

    GtkWidget *win = build_ui(&app);
    gtk_widget_show_all(win);
    gtk_main();
    return 0;
}