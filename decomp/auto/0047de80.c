#include "../decomp.h"

/* per-frame cursor hit-test for a card grid UI; updates hover index at +0x42c */
GAME_FN(0x47de80, THISCALL, uint32_t, sub_47de80, (uint8_t *self)) {
    int32_t local_8, local_4;
    uint32_t r;
    uint8_t *g = GAME_VAR(uint8_t *, 0x5f33e4);

    if (FIELD(uint8_t, g, 0x40) == 0) {
        uint8_t *o = (uint8_t *)FIELD(uint32_t, self, 0xc) + 0x248;
        void **vt = (void **)FIELD(uint32_t, o, 0);
        CALL_THIS(((uint32_t *)vt)[1], o, &local_8, &local_4);
    } else {
        local_8 = FIELD(int32_t, g, 0x4c) + FIELD(int32_t, g, 0x44);
        local_4 = FIELD(int32_t, g, 0x50) + FIELD(int32_t, g, 0x48);
    }

    if (local_8 == FIELD(int32_t, self, 0x414) && local_4 == FIELD(int32_t, self, 0x418)) {
        int32_t cnt = FIELD(int32_t, self, 0x408);
        FIELD(int32_t, self, 0x408) = cnt + 1;
        if (cnt == 3) {
            int32_t idx = FIELD(int32_t, self, 0x42c);
            if (idx >= 0 && idx < 0x32) {
                int32_t k = idx + FIELD(int32_t, self, 0x424) * 0x32;
                if (k >= 0 && k < FIELD(int32_t, self, 0x434)) {
                    uint32_t v = ((uint32_t *)FIELD(uint32_t, self, 0x448))[k];
                    if (GAME_VAR(uint8_t, 0xa53ccc + v * 2) == 0) v = 0;
                    uint8_t *o = self + 0x14;
                    CALL_THIS(((uint32_t *)FIELD(uint32_t, self, 0x14))[9], o, v);
                }
            }
        }
    } else {
        FIELD(int32_t, self, 0x408) = 0;
    }

    FIELD(int32_t, self, 0x414) = local_8;
    FIELD(int32_t, self, 0x418) = local_4;
    FIELD(int32_t, self, 0x42c) = (int32_t)0xfffffff7;

    if (FIELD(uint8_t, self, 0x43d) != 0) {
        r = CALL_THIS(0x47ddc0, self, local_8, local_4, 0xd);
        if ((uint8_t)r) {
            FIELD(int32_t, self, 0x42c) = (int32_t)0xfffffffd;
            return r;
        }
        r = CALL_THIS(0x47ddc0, self, local_8, local_4, 0x10);
        if ((uint8_t)r) {
            FIELD(int32_t, self, 0x42c) = (int32_t)0xfffffffe;
            return r;
        }
    }

    r = CALL_THIS(0x47ddc0, self, local_8, local_4, 1);
    if ((uint8_t)r) {
        FIELD(int32_t, self, 0x42c) = (int32_t)0xffffffff;
        return r;
    }
    r = CALL_THIS(0x47ddc0, self, local_8, local_4, 1);
    if ((uint8_t)r) {
        FIELD(int32_t, self, 0x42c) = (int32_t)0xffffffff;
        return r;
    }
    r = CALL_THIS(0x47ddc0, self, local_8, local_4, 5);
    if ((uint8_t)r) {
        FIELD(int32_t, self, 0x42c) = 0x32;
        return r;
    }
    r = CALL_THIS(0x47ddc0, self, local_8, local_4, 7);
    if ((uint8_t)r) {
        FIELD(int32_t, self, 0x42c) = 0x33;
        return r;
    }

    {
        int32_t x = local_8 - FIELD(int32_t, self, 0x41c);
        int32_t y = local_4 - FIELD(int32_t, self, 0x420);
        if (x < 0 || y < 0) return r;
        int32_t cx = x / 0x37;
        int32_t cy = y / 0x57;
        if (cx < 0 || cx >= 10 || cy < 0 || cy >= 5) return 0;
        if (x % 0x37 >= GAME_VAR(int32_t, 0x5f3004)) return (uint32_t)cx;
        if (y % 0x57 >= GAME_VAR(int32_t, 0x5f3008)) return (uint32_t)cy;
        r = (uint32_t)(cx + cy * 10);
        FIELD(int32_t, self, 0x42c) = (int32_t)r;
        return r;
    }
}
