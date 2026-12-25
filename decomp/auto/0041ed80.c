#include "../decomp.h"

/* per-frame update: when no size is cached, queries a slot's two dimensions (scaled, maybe swapped) and passes them to vtable+0x68; then, if the flag at +0x88 is set, clears it and calls Sprite_DrawRotated */
GAME_FN(0x41ed80, THISCALL, uint32_t, sub_41ed80, (uint32_t *self)) {
    uint8_t *s = (uint8_t *)self;
    uint32_t idx, w, h;
    if (FIELD(uint32_t, s, 0x74) == 0) {
        uint8_t *o = FIELD(uint8_t *, s, 0x8c);
        uint32_t *sub;
        uint32_t *vt;
        uint32_t r;
        uint32_t hh;
        idx = FIELD(uint32_t, s, 0x90);
        sub = FIELD(uint32_t *, o, 0x50);
        CALL_THIS(((uint32_t *)*sub)[0], sub, &idx);
        CALL_THIS(((uint32_t *)FIELD(uint32_t, o, 0))[2], o, idx, 0xffffffff);
        FIELD(uint32_t, FIELD(uint8_t *, o, 0x28), idx * 4) = 0;
        {
            uint32_t *item = FIELD(uint32_t *, FIELD(uint8_t *, o, 0x60), idx * 8 + 4);
            CALL_THIS(((uint32_t *)*item)[0x38 / 4], item, &w, &h);
        }
        if (FIELD(uint32_t, s, 0x84) != 0) {
            w = CALL_STD(GAME_VAR(uint32_t, 0x5da1e0), w, FIELD(uint32_t, s, 0x84), 0x10000);
            hh = CALL_STD(GAME_VAR(uint32_t, 0x5da1e0), h, FIELD(uint32_t, s, 0x84), 0x10000);
            h = hh;
        } else {
            hh = h;
        }
        r = (uint32_t)((int32_t)FIELD(uint32_t, s, 0x80) % 0xb4);
        vt = (uint32_t *)*self;
        if (r == 0) {
            CALL_THIS(vt[0x68 / 4], self, w, hh, 0);
        } else {
            CALL_THIS(vt[0x68 / 4], self, hh, w, 0);
        }
    }
    if ((uint8_t)FIELD(uint8_t, s, 0x88) != 0) {
        uint8_t *o = FIELD(uint8_t *, s, 0x8c);
        uint32_t *sub;
        uint32_t idx2 = FIELD(uint32_t, s, 0x90);
        FIELD(uint8_t, s, 0x88) = 0;
        sub = FIELD(uint32_t *, o, 0x50);
        CALL_THIS(((uint32_t *)*sub)[0], sub, &idx2);
        CALL_THIS(((uint32_t *)FIELD(uint32_t, o, 0))[2], o, idx2, 0xffffffff);
        FIELD(uint32_t, FIELD(uint8_t *, o, 0x28), idx2 * 4) = 0;
        CALL(Sprite_DrawRotated, self,
                   FIELD(uint32_t, FIELD(uint8_t *, o, 0x60), idx2 * 8 + 4),
                   0, 0, FIELD(uint32_t, s, 0x80), FIELD(uint32_t, s, 0x84));
    }
    return (uint32_t)self;
}
