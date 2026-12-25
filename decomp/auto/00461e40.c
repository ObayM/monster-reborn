#include "../decomp.h"

/* draws a UI element onto a target surface, optionally split into three parts */
GAME_FN(0x461e40, THISCALL, void, Panel_DrawWindow,
        (uint8_t *self, uint8_t *target, uint8_t *obj)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t objReg = (uint32_t)(uintptr_t)obj;
    (void)target;

    CALL_THIS(((uint32_t *)*(uint32_t *)self)[0x1c / 4], self, objReg);
    CALL_THIS(((uint32_t *)*(uint32_t *)obj)[0x64 / 4], obj, 0, 0);

    CALL(Panel_GetOpeningRect, self,
              (uint32_t)(uintptr_t)(frame + 0x1c),
              (uint32_t)(uintptr_t)(frame + 0x2c),
              (uint32_t)(uintptr_t)(frame + 0x24),
              (uint32_t)(uintptr_t)(frame + 0x14));
    CALL(Panel_GetPosition, self,
              (uint32_t)(uintptr_t)(frame + 0x10),
              (uint32_t)(uintptr_t)(frame + 0x74));

    if (FIELD(uint32_t, self, 0xec) == 1) {
        uint32_t idx = FIELD(uint32_t, self, 0xc4) - 1;
        if (idx > 4) return;

        if (idx == 0) {
            uint32_t x1 = FIELD(uint32_t, frame, 0x2c);
            uint32_t y1 = FIELD(uint32_t, frame, 0x30);
            uint32_t x2 = FIELD(uint32_t, frame, 0x34);
            uint32_t y2 = FIELD(uint32_t, frame, 0x38);
            int32_t v = (int32_t)FIELD(uint32_t, self, 0xc0);
            uint32_t wU, prodU;
            int32_t w, prod, e, h, q;
            uint32_t hMinusQ, qMinusH, tgt;

            if (v >= 0x80) v = 0x80;
            wU = x2 - x1;
            w = (int32_t)wU;
            prodU = (wU - 0x78u) * (uint32_t)v;
            prod = (int32_t)prodU;
            e = prod / 128;
            h = w / 2;
            q = e / 2;
            hMinusQ = (uint32_t)h - (uint32_t)q;
            qMinusH = (uint32_t)q - (uint32_t)h;

            FIELD(uint32_t, frame, 0x44) = x2;
            FIELD(uint32_t, frame, 0x4c) = x1;
            FIELD(uint32_t, frame, 0x54) = x1 + 0x3cu;
            FIELD(uint32_t, frame, 0x50) = y1;
            FIELD(uint32_t, frame, 0x40) = y1;
            FIELD(uint32_t, frame, 0x58) = y2;
            FIELD(uint32_t, frame, 0x48) = y2;
            FIELD(uint32_t, frame, 0x3c) = x2 - 0x3cu;
            FIELD(uint32_t, frame, 0x18) = hMinusQ;
            FIELD(uint32_t, frame, 0x5c) = hMinusQ + x1;
            FIELD(uint32_t, frame, 0x60) = y1;
            FIELD(uint32_t, frame, 0x68) = y2;
            FIELD(uint32_t, frame, 0x64) = qMinusH + x2;

            tgt = FIELD(uint32_t, frame, 0x70);
            CALL_THIS(((uint32_t *)*(uint32_t *)(uintptr_t)tgt)[4],
                      (void *)(uintptr_t)tgt, objReg,
                      hMinusQ + FIELD(uint32_t, frame, 0x10),
                      FIELD(uint32_t, frame, 0x74),
                      FIELD(uint32_t, frame, 0x14),
                      (uint32_t)(uintptr_t)(frame + 0x5c), 0, 0);

            CALL_THIS(((uint32_t *)*(uint32_t *)(uintptr_t)tgt)[4],
                      (void *)(uintptr_t)tgt, objReg,
                      FIELD(uint32_t, frame, 0x18) +
                          FIELD(uint32_t, frame, 0x10) - 0x3cu,
                      FIELD(uint32_t, frame, 0x74),
                      FIELD(uint32_t, frame, 0x14),
                      (uint32_t)(uintptr_t)(frame + 0x4c), 0, 0);

            CALL_THIS(((uint32_t *)*(uint32_t *)(uintptr_t)tgt)[4],
                      (void *)(uintptr_t)tgt, objReg,
                      (uint32_t)q + (uint32_t)h +
                          FIELD(uint32_t, frame, 0x10),
                      FIELD(uint32_t, frame, 0x74),
                      FIELD(uint32_t, frame, 0x14),
                      (uint32_t)(uintptr_t)(frame + 0x3c), 0, 0);
            return;
        }

        if (idx == 1) {
            uint32_t tgt = FIELD(uint32_t, frame, 0x70);
            CALL_THIS(((uint32_t *)*(uint32_t *)(uintptr_t)tgt)[2],
                      (void *)(uintptr_t)tgt, objReg,
                      FIELD(uint32_t, frame, 0x10),
                      FIELD(uint32_t, frame, 0x74),
                      0, 0, 0);
            return;
        }

        if (idx == 2 || idx == 4) {
            uint32_t x1 = FIELD(uint32_t, frame, 0x2c);
            uint32_t y1 = FIELD(uint32_t, frame, 0x30);
            uint32_t x2 = FIELD(uint32_t, frame, 0x34);
            uint32_t y2 = FIELD(uint32_t, frame, 0x38);
            int32_t v = (int32_t)FIELD(uint32_t, self, 0xc0);
            uint32_t d = 0x80u - (uint32_t)v;
            uint32_t factor = ((int32_t)d > 0) ? d : 0u;
            uint32_t wU, prodU;
            int32_t w, prod, e, h, q;
            uint32_t hMinusQ, qMinusH, tgt;

            wU = x2 - x1;
            w = (int32_t)wU;
            prodU = (wU - 0x78u) * factor;
            prod = (int32_t)prodU;
            e = prod / 128;
            h = w / 2;
            q = e / 2;
            hMinusQ = (uint32_t)h - (uint32_t)q;
            qMinusH = (uint32_t)q - (uint32_t)h;

            FIELD(uint32_t, frame, 0x64) = x2;
            FIELD(uint32_t, frame, 0x4c) = x1;
            FIELD(uint32_t, frame, 0x54) = x1 + 0x3cu;
            FIELD(uint32_t, frame, 0x50) = y1;
            FIELD(uint32_t, frame, 0x60) = y1;
            FIELD(uint32_t, frame, 0x58) = y2;
            FIELD(uint32_t, frame, 0x68) = y2;
            FIELD(uint32_t, frame, 0x5c) = x2 - 0x3cu;
            FIELD(uint32_t, frame, 0x18) = hMinusQ;
            FIELD(uint32_t, frame, 0x3c) = hMinusQ + x1;
            FIELD(uint32_t, frame, 0x40) = y1;
            FIELD(uint32_t, frame, 0x48) = y2;
            FIELD(uint32_t, frame, 0x44) = qMinusH + x2;

            tgt = FIELD(uint32_t, frame, 0x70);
            CALL_THIS(((uint32_t *)*(uint32_t *)(uintptr_t)tgt)[4],
                      (void *)(uintptr_t)tgt, objReg,
                      hMinusQ + FIELD(uint32_t, frame, 0x10),
                      FIELD(uint32_t, frame, 0x74),
                      FIELD(uint32_t, frame, 0x14),
                      (uint32_t)(uintptr_t)(frame + 0x3c), 0, 0);

            CALL_THIS(((uint32_t *)*(uint32_t *)(uintptr_t)tgt)[4],
                      (void *)(uintptr_t)tgt, objReg,
                      FIELD(uint32_t, frame, 0x18) +
                          FIELD(uint32_t, frame, 0x10) - 0x3cu,
                      FIELD(uint32_t, frame, 0x74),
                      FIELD(uint32_t, frame, 0x14),
                      (uint32_t)(uintptr_t)(frame + 0x4c), 0, 0);

            CALL_THIS(((uint32_t *)*(uint32_t *)(uintptr_t)tgt)[4],
                      (void *)(uintptr_t)tgt, objReg,
                      (uint32_t)q + (uint32_t)h +
                          FIELD(uint32_t, frame, 0x10),
                      FIELD(uint32_t, frame, 0x74),
                      FIELD(uint32_t, frame, 0x14),
                      (uint32_t)(uintptr_t)(frame + 0x5c), 0, 0);
            return;
        }
        return;
    }

    {
        uint32_t idx = FIELD(uint32_t, self, 0xc4) - 1;
        if (idx > 4) return;

        if (idx == 1) {
            uint32_t tgt = FIELD(uint32_t, frame, 0x70);
            CALL_THIS(((uint32_t *)*(uint32_t *)(uintptr_t)tgt)[2],
                      (void *)(uintptr_t)tgt, objReg,
                      FIELD(uint32_t, frame, 0x10),
                      FIELD(uint32_t, frame, 0x74),
                      0, 0, 0);
            return;
        }

        if (idx == 0 || idx == 2 || idx == 4) {
            uint32_t tgt = FIELD(uint32_t, frame, 0x70);
            CALL_THIS(((uint32_t *)*(uint32_t *)(uintptr_t)tgt)[4],
                      (void *)(uintptr_t)tgt, objReg,
                      FIELD(uint32_t, frame, 0x1c) +
                          FIELD(uint32_t, frame, 0x10),
                      FIELD(uint32_t, frame, 0x20) +
                          FIELD(uint32_t, frame, 0x74),
                      FIELD(uint32_t, frame, 0x14),
                      (uint32_t)(uintptr_t)(frame + 0x2c),
                      (uint32_t)(uintptr_t)(frame + 0x24),
                      0);
            return;
        }
    }
}
