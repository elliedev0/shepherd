#define MINIAUDIO_IMPLEMENTATION

#include <stdlib.h>
#include <miniaudio.h>
#include <stdio.h>
#include <gtk/gtk.h>
#include "gui.h"

ma_result result;
ma_engine engine;
ma_resource_manager resourceManager;
ma_engine_config engineConfig;


int playsound() {
    ma_sound sound;
    result = ma_sound_init_from_file(&engine, "test.flac", 0, NULL, NULL, &sound);
    if (result != MA_SUCCESS) {
        exit(result);
    }
    ma_sound_start(&sound);
    getchar();
    ma_sound_stop(&sound);
    ma_engine_uninit(&engine);
    return 0;
}

static void on_activate(GtkApplication *app) {
    gtk_init();
    buildGui();
}
void init() {
    app = gtk_application_new ("io.github.ellidev0.shephard",
                                                    G_APPLICATION_DEFAULT_FLAGS);
    engineConfig = ma_engine_config_init();
    engine.pResourceManager = &resourceManager;
    result = ma_engine_init(NULL, &engine);

    if (result != MA_SUCCESS) {
        exit(result);
    }
}
int main(int argc, char* argv[]) {

    init();

    g_signal_connect (app, "activate", G_CALLBACK (on_activate), NULL);

    return g_application_run (G_APPLICATION (app), argc, argv);

}
