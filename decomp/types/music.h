/* Music: a looping DirectSound buffer, and the thread that keeps it filled from an audio reader */
#pragma once
#include "std.h"

typedef struct StreamBuffer {   /* vtable StreamBuffer_Vtable, base StreamBuffer_BaseVtable */
    uint32_t vtbl;              /* 0x00 */
    uint32_t device;            /* 0x04 */
    uint32_t buffer;            /* 0x08  IDirectSoundBuffer */
    uint32_t reader;            /* 0x0c  see audio_reader.h */
    uint32_t pending;           /* 0x10 */
    uint32_t offset;            /* 0x14  where the next fill goes */
    uint32_t unknown_18;        /* 0x18 */
    uint32_t size;              /* 0x1c  bytes */
    uint32_t length_ms;         /* 0x20 */
} StreamBuffer;
_Static_assert(sizeof(StreamBuffer) == 0x24, "StreamBuffer");

enum {
    STREAMBUFFER_DELETE = 0x00,
    STREAMBUFFER_CLEAR_STATE = 0x04,
    STREAMBUFFER_CREATE_BUFFER = 0x08,
    STREAMBUFFER_FILL = 0x0c,
    STREAMBUFFER_GET_OFFSET = 0x10,
    STREAMBUFFER_REWIND = 0x14,
    STREAMBUFFER_GET_SIZE = 0x18,
    STREAMBUFFER_SILENCE = 0x1c,
};

/* A thread (vtable Music_ThreadVtable) with a second, virtual base at 0x6c that the rest of the game calls
 * through (vtable Music_Vtable). Those methods get the address of 0x6c as this, so their offsets are negative */
typedef struct Music {
    uint32_t vtbl;              /* 0x00 */
    uint8_t thread[0xc];        /* 0x04 */
    uint32_t vbtable;           /* 0x10 */
    uint8_t unknown_14;         /* 0x14 */
    uint8_t looping;            /* 0x15 */
    uint8_t opened;             /* 0x16 */
    uint8_t prepared;           /* 0x17 */
    uint32_t start_ms;          /* 0x18 */
    uint32_t event;             /* 0x1c */
    SharedRef factory;          /* 0x20  AudioReaderFactory */
    uint32_t reader;            /* 0x30 */
    String path;                /* 0x34 */
    int32_t volume;             /* 0x44 */
    uint32_t device;            /* 0x48 */
    uint32_t buffer_ms;         /* 0x4c */
    StreamBuffer *stream;       /* 0x50 */
    uint32_t dsound_buffer;     /* 0x54 */
    uint32_t last_cursor;       /* 0x58 */
    uint32_t bytes_played;      /* 0x5c */
    uint32_t unknown_60;        /* 0x60 */
    uint32_t total_size;        /* 0x64 */
    uint32_t unknown_68;        /* 0x68 */
    uint32_t base_vtbl;         /* 0x6c */
} Music;
_Static_assert(sizeof(Music) == 0x70, "Music");
_Static_assert(offsetof(Music, reader) == 0x30, "Music.reader");
_Static_assert(offsetof(Music, stream) == 0x50, "Music.stream");

enum {
    MUSIC_OPEN_FILE = 0x00,
    MUSIC_PLAY = 0x04,
    MUSIC_STOP = 0x08,
    MUSIC_IS_PLAYING = 0x0c,
    MUSIC_GET_FREQUENCY = 0x10,
    MUSIC_SET_FREQUENCY = 0x14,
    MUSIC_GET_DURATION_MS = 0x18,
    MUSIC_GET_VOLUME = 0x1c,
    MUSIC_SET_VOLUME = 0x20,
    MUSIC_GET_POSITION_MS = 0x24,
    MUSIC_GET_FORMAT = 0x28,
    MUSIC_DELETE = 0x2c,
    MUSIC_CLOSE = 0x30,
    MUSIC_SET_FACTORY = 0x34,
    MUSIC_GET_FACTORY = 0x38,
    MUSIC_SET_START_MS = 0x3c,
    MUSIC_GET_START_MS = 0x40,
    MUSIC_SET_LOOPING = 0x44,
    MUSIC_IS_LOOPING = 0x48,
};
