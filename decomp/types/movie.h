/* Movies: the DirectShow player (vtable Movie_Vtable), the silent stand-in (NoMovie_Vtable) and the front that holds one */
#pragma once
#include "frame_hook.h"
#include "surface.h"
#include "display.h"

/* holds the IAMMultiMediaStream (vtable MovieStream_Vtable) */
typedef struct MovieStream {
    uint32_t vtbl;              /* 0x00 */
    uint32_t com;               /* 0x04 */
} MovieStream;

typedef struct Movie {
    uint32_t vtbl;              /* 0x00 */
    Hook hook;                  /* 0x04  its drawing methods get this, not the Movie */
    Surface frame;              /* 0x14 */
    Surface frame_32bit;        /* 0x94 */
    uint8_t unknown_114[0x0c];  /* 0x114 */
    uint8_t active;             /* 0x120 */
    int32_t x;                  /* 0x124 */
    int32_t y;                  /* 0x128 */
    uint8_t unknown_12c;        /* 0x12c */
    uint8_t opened;             /* 0x12d */
    uint8_t unknown_12e[0x32];  /* 0x12e */
    uint8_t path[0x10];         /* 0x160  wide string */
    int32_t play_count;         /* 0x170 */
    uint32_t unknown_174;       /* 0x174 */
    uint8_t mode_byte;          /* 0x178 */
    int32_t frame_width;        /* 0x17c */
    int32_t frame_height;       /* 0x180 */
    int32_t width;              /* 0x184  drawn size when stretching */
    int32_t height;             /* 0x188 */
    uint8_t stretch;            /* 0x18c */
    uint8_t center;             /* 0x18d */
    int32_t volume;             /* 0x190 */
    uint8_t ready;              /* 0x194 */
    uint8_t has_audio;          /* 0x195 */
    uint32_t saved_time[2];     /* 0x198  100 ns units */
    uint32_t unknown_1a0[2];    /* 0x1a0 */
    uint32_t mm_stream;         /* 0x1a8  IAMMultiMediaStream */
    uint32_t stream;            /* 0x1ac  IMultiMediaStream */
    uint32_t video;             /* 0x1b0  IMediaStream */
    uint32_t ddraw_video;       /* 0x1b4 */
    uint32_t sample;            /* 0x1b8 */
    uint32_t audio;             /* 0x1bc  volume control */
    uint32_t unknown_1c0;       /* 0x1c0 */
    uint8_t owns_stream;        /* 0x1c4 */
    MovieStream *holder;        /* 0x1c8 */
    uint32_t unknown_1cc;       /* 0x1cc */
} Movie;
_Static_assert(sizeof(Movie) == 0x1d0, "Movie");
_Static_assert(offsetof(Movie, path) == 0x160, "Movie.path");
_Static_assert(offsetof(Movie, mm_stream) == 0x1a8, "Movie.mm_stream");

/* vtable MovieRef_Vtable, forwards to whichever player it made */
typedef struct MovieRef {
    uint32_t vtbl;              /* 0x00 */
    uint8_t owns;               /* 0x04 */
    void *player;               /* 0x08  Movie or the stand-in */
} MovieRef;
_Static_assert(sizeof(MovieRef) == 0x0c, "MovieRef");

enum {
    MOVIE_DELETE = 0x00,
    MOVIE_OPEN = 0x04,
    MOVIE_CLOSE = 0x08,
    MOVIE_STOP = 0x0c,
    MOVIE_PAUSE = 0x10,
    MOVIE_PLAY = 0x14,
    MOVIE_IS_PLAYING = 0x1c,
    MOVIE_GET_POSITION = 0x28,
    MOVIE_SEEK = 0x2c,
    MOVIE_GET_DURATION = 0x30,
    MOVIE_SET_VOLUME = 0x34,
    MOVIE_GET_VOLUME = 0x38,
    MOVIE_SET_POSITION = 0x44,
    MOVIE_SET_SIZE = 0x54,
    MOVIE_HAS_AUDIO = 0x60,
    MOVIE_IS_OPEN = 0x64,
};
