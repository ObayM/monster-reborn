#include "../decomp.h"

/* chooses the hovered/selected entry (field 0x20) from the cursor position */
static void Probe_4888f0(uint32_t self, uint8_t *frame, uint32_t wpos, uint32_t hpos) {
    uint32_t obj = FIELD(uint32_t, self, 0x74);
    CALL_THIS(((uint32_t *)*(uint32_t *)obj)[0], obj, (int32_t *)(frame + 0x10));
    uint32_t ui = self + 0x24;
    CALL_THIS(((uint32_t *)*(uint32_t *)ui)[2], ui, *(int32_t *)(frame + 0x10), -1);
    FIELD(uint32_t *, ui, 0x28)[*(int32_t *)(frame + 0x10)] = 0;
    uint32_t sub = FIELD(uint32_t, FIELD(uint32_t, ui, 0x60) + (uint32_t)*(int32_t *)(frame + 0x10) * 8, 4);
    CALL_THIS(((uint32_t *)*(uint32_t *)sub)[0x38 / 4], sub,
              (int32_t *)(frame + wpos), (int32_t *)(frame + hpos));
}

GAME_FN(0x4888f0, THISCALL, int32_t, sub_4888f0, (uint32_t self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t g = GAME_VAR(uint32_t, Pointer_Object);

    if (FIELD(uint8_t, g, 0x40) != 0) {
        *(int32_t *)(frame + 0x14) = FIELD(int32_t, g, 0x4c) + FIELD(int32_t, g, 0x44);
        *(int32_t *)(frame + 0x18) = FIELD(int32_t, g, 0x50) + FIELD(int32_t, g, 0x48);
    } else {
        uint32_t o = GAME_VAR(uint32_t, 0x5f33e0);
        CALL_THIS(((uint32_t *)*(uint32_t *)o)[1], o,
                  (int32_t *)(frame + 0x14), (int32_t *)(frame + 0x18));
    }

    int32_t mode = FIELD(int32_t, self, 0x10);
    if (mode == 2) {
        int32_t v = FIELD(int32_t, FIELD(uint32_t, self, 0x2c), 0x44);
        *(int32_t *)(frame + 0x10) = 8;
        *(int32_t *)(frame + 0xc) = -1;
        Probe_4888f0(self, frame, 0x1c, 0x20);

        int32_t x = *(int32_t *)(frame + 0x14);
        int32_t y = *(int32_t *)(frame + 0x18);
        int32_t w = *(int32_t *)(frame + 0x1c);
        int32_t h = *(int32_t *)(frame + 0x20);
        int32_t d = v / 1000;
        if (d <= x && x < d + w) {
            int32_t r = v % 1000;
            if (r <= y && y < r + h) {
                *(int32_t *)(frame + 0xc) = ((y - r) * 5) / h;
            }
        }
    } else if (mode == 3) {
        int32_t v = FIELD(int32_t, FIELD(uint32_t, self, 0x2c), 0x7c);
        *(int32_t *)(frame + 0x10) = 0xf;
        *(int32_t *)(frame + 0xc) = -2;
        Probe_4888f0(self, frame, 0x20, 0x1c);

        int32_t x = *(int32_t *)(frame + 0x14);
        int32_t y = *(int32_t *)(frame + 0x18);
        int32_t w = *(int32_t *)(frame + 0x20);
        int32_t h = *(int32_t *)(frame + 0x1c);
        int32_t d = v / 1000;
        if (d <= x && x < d + w) {
            int32_t r = v % 1000;
            if (r <= y && y < r + h) {
                *(int32_t *)(frame + 0xc) = ((y - r) * 5) / h + 5;
            }
        }
    } else if (mode == 4) {
        *(int32_t *)(frame + 0xc) = -3;
        *(int32_t *)(frame + 0x1c) = 0x110;
        int32_t i = 10;
        do {
            uint32_t p = FIELD(uint32_t, self, 0x2c);
            int32_t off = *(int32_t *)(frame + 0x1c);
            int32_t v = FIELD(int32_t, p + (uint32_t)off, 0xc) + FIELD(int32_t, p, 0x114);
            *(int32_t *)(frame + 0x10) = i + 0x19;
            Probe_4888f0(self, frame, 0x20, 0x24);

            int32_t x = *(int32_t *)(frame + 0x14);
            int32_t y = *(int32_t *)(frame + 0x18);
            int32_t w = *(int32_t *)(frame + 0x20);
            int32_t h = *(int32_t *)(frame + 0x24);
            int32_t d = v / 1000;
            if (d <= x && x < d + w) {
                int32_t r = v % 1000;
                if (r <= y && y < r + h) {
                    *(int32_t *)(frame + 0xc) = i;
                }
            }

            *(int32_t *)(frame + 0x1c) = *(int32_t *)(frame + 0x1c) + 8;
            i++;
        } while (i - 10 < 2);
    }

    int32_t res = *(int32_t *)(frame + 0xc);
    if (FIELD(int32_t, self, 0x20) != res) {
        FIELD(int32_t, self, 0x20) = res;
        FIELD(int32_t, self, 0x1c) = 0;
    }
    return res;
}
