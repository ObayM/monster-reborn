#include "../pictures.h"

/* opens the music *what (0x20000000 plus its number) and starts it; 0 when that failed */
#define MUSIC GAME_VAR(uint32_t, 0xa538ac)
struct ref { uint32_t vt, held; struct ref *prev, *next; };
GAME_FN(0x5c1630, CDECLCALL, uint8_t, PlayMusic_5c1630, (uint32_t *what))
{
    uint32_t n = *what;
    if ((n & 0xf0000000) != 0x20000000) return 0;
    n &= 0xfffffff;
    if (n > CALL_CDECL(0x5c15b0)) return 0;
    uint8_t *entry = (uint8_t *)0x5f0a30 + n * 16, *o = (uint8_t *)CALL_CDECL(0x54a1d0, 0x50);
    if (o) {
        FIELD(uint32_t, o, 0) = 0x5dc13c;
        uint8_t *stream = o + 4;
        stream[0] = 0;
        FIELD(uint32_t, stream, 4) = 0;
        struct ref *file = (struct ref *)(o + 0xc);
        *file = (struct ref){ 0x5dbe40, 0, 0, 0 };
        o[0x1c] = (uint8_t)(uintptr_t)what;
        CALL_THIS(0x402850, o + 0x1c, 0);
        FIELD(uint32_t, o, 0x44) = 0;
        FIELD(uint32_t, o, 0x40) = 0x5dc180;
        FIELD(uint32_t, o, 0x4c) = 0;
        FIELD(uint32_t, o, 0x48) = 0;
        FIELD(uint32_t, o, 0) = 0x5dc0ec;
        uint32_t made = CALL_CDECL(0x490550);
        if (stream[0]) {
            uint32_t old = CALL_THIS(0x40f060, stream);
            if (old) CALL_THIS(VIRTUAL(old, 0x2c), old, 1);
        } else FIELD(uint32_t, stream, 4) = 0;
        if (made) { FIELD(uint32_t, stream, 4) = made; stream[0] = 1; }
        o[0x2c] = 0;
        CALL_THIS(VIRTUAL(file, 4), file);
        uint32_t *reader = (uint32_t *)CALL_CDECL(0x54a1d0, 4);
        if (reader) *reader = 0x5dbe48;
        file->held = (uint32_t)(uintptr_t)reader;
        file->prev = file->next = file;
        struct ref *copy = (struct ref *)(guest_frame() - 16);   /* passed by value */
        *copy = (struct ref){ 0x5dbe40, file->held, file, file };
        file->prev = file->next = copy;
        guest_shift(-16);
        uint32_t to = CALL_THIS(0x477c20, stream);
        guest_shift(16);
        CALL_THIS(VIRTUAL(to, 0x34), to, copy->vt, copy->held, copy->prev, copy->next);
        o[0x34] = 0;
        o[0x35] = 0;
        FIELD(uint32_t, o, 0x38) = 0;
        FIELD(uint32_t, o, 0x3c) = 0;
    }
    MUSIC = (uint32_t)(uintptr_t)o;
    if (!o || CALL_THIS(VIRTUAL(o, 4), o, (n << 8) + GAME_VAR(uint32_t, 0xa538c0)) || CALL_THIS(VIRTUAL(MUSIC, 0x24), MUSIC, entry[4])) goto failed;
    GAME_VAR(uint32_t, 0xa538a8) = *what;
    GAME_VAR(uint32_t, 0xa538b0) = FIELD(uint32_t, entry, 8);
    GAME_VAR(uint32_t, 0xa538b4) = 0;
    CALL_THIS(VIRTUAL(MUSIC, 0x34), MUSIC, -10000);
    if (CALL_THIS(VIRTUAL(MUSIC, 0xc), MUSIC)) goto failed;
    int volume = (int)(FIELD(uint32_t, entry, 0xc) * GAME_VAR(uint32_t, 0x5f0a24)) / 127;
    volume = (int)((uint32_t)volume * GAME_VAR(uint32_t, 0x5f0a28)) / 127;
    uint32_t methods = FIELD(uint32_t, MUSIC, 0), db = CALL_CDECL(0x5c0f40, &volume);
    if (!CALL_THIS(FIELD(uint32_t, methods, 0x34), MUSIC, db)) return 1;
failed:
    CALL_CDECL(0x5c19e0);
    return 0;
}
