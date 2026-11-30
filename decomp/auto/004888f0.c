#include "../decomp.h"

/* common step: pick slot idx, clear its entry, and ask its sub-object for its width/height */
static void Probe_4888f0(uint32_t self, int32_t *idx, int32_t *w, int32_t *h) {
    uint32_t obj = FIELD(uint32_t, self, 0x74);
    CALL_THIS(((uint32_t *)*(uint32_t *)obj)[0], obj, idx);
    uint32_t ui = self + 0x24;
    CALL_THIS(((uint32_t *)*(uint32_t *)ui)[2], ui, *idx, -1);
    FIELD(uint32_t *, ui, 0x28)[*idx] = 0;
    uint32_t sub = FIELD(uint32_t, FIELD(uint32_t, ui, 0x60) + (uint32_t)*idx * 8, 4);
    CALL_THIS(((uint32_t *)*(uint32_t *)sub)[0x38 / 4], sub, w, h);
}

/* updates the hovered/selected item index (field 0x20) from the cursor position */
GAME_FN(0x4888f0, THISCALL, void, sub_4888f0, (uint32_t self)) {
    int32_t x, y, w = 0, h = 0, idx = 0, res = 0;
    uint32_t g = GAME_VAR(uint32_t, 0x5f33e4);

    if (FIELD(uint8_t, g, 0x40) != 0) {
        x = FIELD(int32_t, g, 0x4c) + FIELD(int32_t, g, 0x44);
        y = FIELD(int32_t, g, 0x50) + FIELD(int32_t, g, 0x48);
    } else {
        uint32_t o = GAME_VAR(uint32_t, 0x5f33e0);
        CALL_THIS(((uint32_t *)*(uint32_t *)o)[1], o, &x, &y);
    }

    int32_t mode = FIELD(int32_t, self, 0x10);
    if (mode == 2) {
        int32_t v = FIELD(int32_t, FIELD(uint32_t, self, 0x2c), 0x44);
        res = -1;
        idx = 8;
        Probe_4888f0(self, &idx, &w, &h);
        int32_t d = v / 1000;
        if (d <= x && x < d + w) {
            int32_t r = v % 1000;
            if (r <= y && y < r + h) {
                res = ((y - r) * 5) / h;
            }
        }
    } else if (mode == 3) {
        int32_t v = FIELD(int32_t, FIELD(uint32_t, self, 0x2c), 0x7c);
        res = -2;
        idx = 0xf;
        Probe_4888f0(self, &idx, &w, &h);
        int32_t d = v / 1000;
        if (d <= x && x < d + w) {
            int32_t r = v % 1000;
            if (r <= y && y < r + h) {
                res = ((y - r) * 5) / h + 5;
            }
        }
    } else if (mode == 4) {
        int32_t i = 10;
        int32_t off = 0x110;
        res = -3;
        do {
            uint32_t p = FIELD(uint32_t, self, 0x2c);
            int32_t v = FIELD(int32_t, p + (uint32_t)off, 0xc) + FIELD(int32_t, p, 0x114);
            idx = i + 0x19;
            Probe_4888f0(self, &idx, &w, &h);
            int32_t d = v / 1000;
            if (d <= x && x < d + w) {
                int32_t r = v % 1000;
                if (r <= y && y < r + h) {
                    res = i;
                }
            }
            off += 8;
            i++;
        } while (i - 10 < 2);
    }

    if (FIELD(int32_t, self, 0x20) != res) {
        FIELD(int32_t, self, 0x20) = res;
        FIELD(int32_t, self, 0x1c) = 0;
    }
}
