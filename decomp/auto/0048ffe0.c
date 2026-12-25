#include "../types/music.h"

/* length of a NUL terminated text */
static uint32_t Text_Length(const char *text)
{
    uint32_t len = 0;
    while (text[len] != 0) len++;
    return len;
}

/* closes the old reader and opens self->path through the music factory; 0 ok, 2 for an empty path,
 * 3 when the factory returns no reader */
GAME_FN(0x48ffe0, THISCALL, uint32_t, Music_OpenReader, (Music *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *ref = (uint32_t *)(frame + 0x14);
    uint32_t *str = (uint32_t *)(frame + 0x24);
    uint32_t ref_addr = (uint32_t)(frame + 0x14);
    uint32_t str_addr = (uint32_t)(frame + 0x24);
    const char *p;
    uint32_t len, r, sub, vt, obj, ptr;

    p = (const char *)ADDR(String_Blank);
    len = Text_Length(p);
    r = CALL(String_CompareSub, &self->path, 0, self->path.length, ADDR(String_Blank), len);
    if (r == 0 || self->path.length == 0) {
        return 2;
    }

    sub = FIELD(uint32_t, self->vbtable, 4) + (uint32_t)self + 0x10;
    vt = FIELD(uint32_t, sub, 0);
    CALL_THIS(FIELD(uint32_t, vt, MUSIC_CLOSE), sub);

    p = String_Text(&self->path);
    frame[0x24] = ORIG_STACK(uint8_t, 0x13);
    CALL(String_Tidy, str_addr, 0);

    len = Text_Length(p);
    if ((uint8_t)CALL(String_Reserve, str_addr, len, 1) != 0) {
        uint8_t *d = (uint8_t *)str[1];
        uint32_t i;
        for (i = 0; i < len; i++) d[i] = (uint8_t)p[i];
        str[2] = len;
        ((uint8_t *)str[1])[len] = 0;
    }

    sub = FIELD(uint32_t, self->vbtable, 4) + (uint32_t)self + 0x10;
    vt = FIELD(uint32_t, sub, 0);
    r = CALL_THIS(FIELD(uint32_t, vt, MUSIC_GET_FACTORY), sub, ref_addr);
    obj = FIELD(uint32_t, r, 4);
    vt = FIELD(uint32_t, obj, 0);
    self->reader = CALL_THIS(FIELD(uint32_t, vt, 4), obj, str_addr);

    ref[0] = ADDR(AudioFactoryRef_Vtable);
    if (ref[2] != 0) {
        if (ref[2] == ref_addr) {
            if (ref[1] != 0) {
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, ref[1], 0), 0), ref[1], 1);
            }
        } else {
            FIELD(uint32_t, ref[2], 0xc) = ref[3];
            FIELD(uint32_t, ref[3], 8) = ref[2];
        }
        ref[3] = 0;
        ref[2] = 0;
    }
    ptr = str[1];
    ref[1] = 0;
    ref[0] = ADDR(BaseRef_Vtable);

    if (ptr != 0) {
        uint8_t c = FIELD(uint8_t, ptr, -1);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, ptr - 1);
        } else {
            FIELD(uint8_t, ptr, -1) = (uint8_t)(c - 1);
        }
    }

    obj = self->reader;
    str[1] = 0;
    str[2] = 0;
    str[3] = 0;
    if (obj == 0) {
        return 3;
    }

    vt = FIELD(uint32_t, obj, 0);
    CALL_THIS(FIELD(uint32_t, vt, 0x1c), obj, (uint32_t)self->looping);
    obj = self->reader;
    vt = FIELD(uint32_t, obj, 0);
    r = CALL_THIS(FIELD(uint32_t, vt, 0x24), obj);
    self->total_size = r;
    if (r == 0) {
        self->total_size = 0xfffffffe;
    }
    self->bytes_played = 0;
    self->opened = 1;
    return 0;
}
