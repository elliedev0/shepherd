#pragma once
#include <glib-object.h>

G_BEGIN_DECLS

#define SONG_TYPE_OBJECT (song_object_get_type ())
G_DECLARE_FINAL_TYPE(SongObject, song_object, SONG, OBJECT, GObject)

SongObject *song_object_new (void);

G_END_DECLS
