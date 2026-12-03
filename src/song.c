#include "song.h"
#include <glib-object.h>

struct _SongObject {
    GObject parent_instance;

    char *name;
    char* album;
    int length;
};

G_DEFINE_TYPE(SongObject, song_object, G_TYPE_OBJECT)

static void
song_object_dispose (GObject *object) {
    SongObject *self = SONG_OBJECT (object);
    G_OBJECT_CLASS (song_object_parent_class)->dispose (object);
}
static void
song_object_finalize(GObject *object)
{
    SongObject *self = SONG_OBJECT (object);
    g_clear_pointer(&self->name, g_free);
    G_OBJECT_CLASS (song_object_parent_class)->finalize (object);
}

static void
song_object_class_init(SongObjectClass *klass) {
    GObjectClass *object_class = G_OBJECT_CLASS (klass);
    object_class->dispose = song_object_dispose;
    object_class->finalize = song_object_finalize;
}
static void song_object_init(SongObject *self) {
    self->name = g_strdup("Default");
    self->length = 0;
}

SongObject *
song_object_new(void) {
    return g_object_new(SONG_TYPE_OBJECT, NULL);
}
