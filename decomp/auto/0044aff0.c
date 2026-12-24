#include "../decomp.h"

static void RefDec_44aff0(uint32_t p) {
    if (p != 0) {
        uint8_t c = *(uint8_t *)(p - 1);
        if (c != 0 && c != 0xff) {
            *(uint8_t *)(p - 1) = (uint8_t)(c - 1);
        } else {
            CALL_CDECL(0x54a2d0, p - 1);
        }
    }
}

/* resets buffer, checks callback, builds temporary struct for assignment and decrements refcount */
GAME_FN(0x44aff0, THISCALL, uint32_t, sub_44aff0,
        (uint8_t *self, uint32_t p0, uint32_t p1, uint32_t p2, uint32_t p3)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *esi = self + 0x14;

    CALL_THIS(0x55d890, esi);
    FIELD(uint8_t, esi, 0x14) = 1;
    FIELD(uint32_t, esi, 0x18) = 0;

    uint32_t oldEnd = FIELD(uint32_t, esi, 0x0c);
    uint32_t begin = FIELD(uint32_t, esi, 0x08);
    FIELD(uint32_t, frame, 0x10) = oldEnd;
    FIELD(uint32_t, esi, 0x0c) = begin;

    if (CALL_THIS(0x44ad50, self, 0) != 0) {
        RefDec_44aff0(p1);
        return 1;
    }

    uint32_t initWord = *(uint32_t *)(frame - 0x10);
    uint8_t c = *(uint8_t *)(frame + 0x24);

    uint32_t sav0 = FIELD(uint32_t, frame, 0x00);
    uint32_t sav1 = FIELD(uint32_t, frame, 0x04);
    uint32_t sav2 = FIELD(uint32_t, frame, 0x08);
    uint32_t sav3 = FIELD(uint32_t, frame, 0x0c);

    FIELD(uint32_t, frame, 0x00) = (initWord & 0xffffff00u) | (uint32_t)c;
    FIELD(uint32_t, frame, 0x04) = 0;
    FIELD(uint32_t, frame, 0x08) = 0;
    FIELD(uint32_t, frame, 0x0c) = 0;

    FIELD(uint32_t, frame, 0x10) = (uint32_t)(frame - 0x10);

    CALL_THIS(0x403f40, (uint32_t)(frame + 0x00), (uint32_t)(frame + 0x24), 0,
              GAME_VAR(uint32_t, 0x5da354));

    uint32_t w0 = FIELD(uint32_t, frame, 0x00);
    uint32_t w1 = FIELD(uint32_t, frame, 0x04);
    uint32_t w2 = FIELD(uint32_t, frame, 0x08);
    uint32_t w3 = FIELD(uint32_t, frame, 0x0c);

    uint32_t ret = CALL_THIS(0x55d970, esi, w0, w1, w2, w3);

    FIELD(uint32_t, frame, 0x00) = sav0;
    FIELD(uint32_t, frame, 0x04) = sav1;
    FIELD(uint32_t, frame, 0x08) = sav2;
    FIELD(uint32_t, frame, 0x0c) = sav3;

    CALL_THIS(0x55d890, esi);
    RefDec_44aff0(p1);
    return ret;
}
