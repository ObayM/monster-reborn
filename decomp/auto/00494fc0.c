#include "../decomp.h"

/* releases a circular-list shared pointer at p (obj at +4, next at +8, prev at +0xc) */
static void SharedRef_Release_inl(uint8_t *p) {
    uint32_t next = FIELD(uint32_t, p, 8);
    if (next != 0) {
        if (next == (uint32_t)p) {
            uint32_t obj = FIELD(uint32_t, p, 4);
            if (obj != 0) {
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0), obj, 1);
            }
        } else {
            uint32_t prev = FIELD(uint32_t, p, 0xc);
            FIELD(uint32_t, next, 0xc) = prev;
            FIELD(uint32_t, FIELD(uint32_t, p, 0xc), 8) = FIELD(uint32_t, p, 8);
        }
        FIELD(uint32_t, p, 0xc) = 0;
        FIELD(uint32_t, p, 8) = 0;
    }
    FIELD(uint32_t, p, 4) = 0;
}

/* destructor of an object holding a string buffer and two shared refs */
GAME_FN(0x494fc0, THISCALL, void, MusicPlayer_Destruct, (uint8_t *self)) {
    uint8_t *sb = self + 0x1c;
    uint32_t len;
    const uint8_t *src = (const uint8_t *)ADDR(String_Blank);
    uint32_t i;
    uint32_t data;

    FIELD(uint32_t, self, 0) = ADDR(MusicPlayer_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(MusicPlayer_Vtable) + 0x14), self);

    len = 0;
    while (src[len] != 0) len++;

    if ((uint8_t)CALL(String_Reserve, sb, len, 1) != 0) {
        uint8_t *dst = (uint8_t *)FIELD(uint32_t, sb, 4);
        for (i = 0; i < len; i++) dst[i] = src[i];
        CALL(String_SetLength, sb, len);
    }

    {
        uint32_t o = FIELD(uint32_t, self, 8);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, o, 0), 0x30), o);
    }

    FIELD(uint32_t, self + 0x40, 0) = ADDR(MusicDataRef_Vtable);
    SharedRef_Release_inl(self + 0x40);
    FIELD(uint32_t, self + 0x40, 0) = ADDR(BaseRef_Vtable);

    data = FIELD(uint32_t, sb, 4);
    if (data != 0) {
        uint8_t *rc = (uint8_t *)(data - 1);
        uint8_t c = *rc;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, rc);
        } else {
            *rc = (uint8_t)(c - 1);
        }
    }
    FIELD(uint32_t, sb, 4) = 0;
    FIELD(uint32_t, sb, 8) = 0;
    FIELD(uint32_t, sb, 0xc) = 0;

    FIELD(uint32_t, self + 0xc, 0) = ADDR(AudioFactoryRef_Vtable);
    SharedRef_Release_inl(self + 0xc);
    FIELD(uint32_t, self + 0xc, 0) = ADDR(BaseRef_Vtable);

    if (FIELD(uint8_t, self, 4) != 0) {
        uint32_t o = FIELD(uint32_t, self, 8);
        if (o != 0) {
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, o, 0), 0x2c), o, 1);
        }
    }
    FIELD(uint32_t, self, 0) = ADDR(MovieBase_Vtable);
}
