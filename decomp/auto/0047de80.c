#include "../decomp.h"

/* cursor hit-test against the card grid; updates hover index at +0x42c */
GAME_FN(0x47de80, THISCALL, uint32_t, CardAlbum_UpdatePointed, (uint8_t *self)) {
    uint8_t *g = GAME_VAR(uint8_t *, ADDR(Pointer_Object));
    uint8_t *fr = (uint8_t *)guest_frame();
    int32_t *px = (int32_t *)(fr + 0x10);
    int32_t *py = (int32_t *)(fr + 0x14);
    int32_t x, y;
    uint32_t r;

    if (FIELD(uint8_t, g, 0x40) == 0) {
        uint8_t *o = (uint8_t *)FIELD(uint32_t, self, 0xc) + 0x248;
        uint32_t *vt = (uint32_t *)FIELD(uint32_t, o, 0);
        CALL_THIS(vt[1], o, px, py);
    } else {
        *px = (int32_t)((uint32_t)FIELD(int32_t, g, 0x4c) + (uint32_t)FIELD(int32_t, g, 0x44));
        *py = (int32_t)((uint32_t)FIELD(int32_t, g, 0x50) + (uint32_t)FIELD(int32_t, g, 0x48));
    }

    x = *px;
    y = *py;

    if (x == FIELD(int32_t, self, 0x414) && y == FIELD(int32_t, self, 0x418)) {
        int32_t cnt = FIELD(int32_t, self, 0x408);
        FIELD(int32_t, self, 0x408) = (int32_t)((uint32_t)cnt + 1u);
        if (cnt == 3) {
            int32_t idx = FIELD(int32_t, self, 0x42c);
            if (idx >= 0 && idx < 0x32) {
                int32_t k = (int32_t)((uint32_t)idx +
                                      (uint32_t)FIELD(int32_t, self, 0x424) * 0x32u);
                if (k >= 0 && k < FIELD(int32_t, self, 0x434)) {
                    uint32_t v = ((uint32_t *)FIELD(uint32_t, self, 0x448))[k];
                    if (GAME_VAR(uint8_t, ADDR(Trunk_Cards) + v * 2u) == 0) v = 0;
                    CALL_THIS(((uint32_t *)FIELD(uint32_t, self, 0x14))[9], self + 0x14, v);
                    x = *px;
                    y = *py;
                }
            }
        }
    } else {
        FIELD(int32_t, self, 0x408) = 0;
    }

    FIELD(int32_t, self, 0x414) = x;
    FIELD(int32_t, self, 0x418) = y;
    FIELD(int32_t, self, 0x42c) = (int32_t)0xfffffff7;

    if (FIELD(uint8_t, self, 0x43d) != 0) {
        r = CALL(CardAlbum_IsInButton, self, x, y, 0xd);
        if ((uint8_t)r) {
            FIELD(int32_t, self, 0x42c) = (int32_t)0xfffffffd;
            return r;
        }
        r = CALL(CardAlbum_IsInButton, self, x, y, 0x10);
        if ((uint8_t)r) {
            FIELD(int32_t, self, 0x42c) = (int32_t)0xfffffffe;
            return r;
        }
    }

    r = CALL(CardAlbum_IsInButton, self, x, y, 1);
    if ((uint8_t)r) {
        FIELD(int32_t, self, 0x42c) = (int32_t)0xffffffff;
        return r;
    }
    r = CALL(CardAlbum_IsInButton, self, x, y, 1);
    if ((uint8_t)r) {
        FIELD(int32_t, self, 0x42c) = (int32_t)0xffffffff;
        return r;
    }
    r = CALL(CardAlbum_IsInButton, self, x, y, 5);
    if ((uint8_t)r) {
        FIELD(int32_t, self, 0x42c) = 0x32;
        return r;
    }
    r = CALL(CardAlbum_IsInButton, self, x, y, 7);
    if ((uint8_t)r) {
        FIELD(int32_t, self, 0x42c) = 0x33;
        return r;
    }

    x = *px;
    y = *py;
    {
        int32_t dx = (int32_t)((uint32_t)x - (uint32_t)FIELD(int32_t, self, 0x41c));
        int32_t dy = (int32_t)((uint32_t)y - (uint32_t)FIELD(int32_t, self, 0x420));
        int32_t cx, cy;
        if (dx < 0 || dy < 0) return r;
        cx = dx / 0x37;
        cy = dy / 0x57;
        if (cx < 0 || cx >= 10 || cy < 0 || cy >= 5) return 0;
        if (dx % 0x37 >= CardArt_MiniWidth) return (uint32_t)cx;
        if (dy % 0x57 >= CardArt_MiniHeight) return (uint32_t)cy;
        r = (uint32_t)(cx + cy * 10);
        FIELD(int32_t, self, 0x42c) = (int32_t)r;
        return r;
    }
}
