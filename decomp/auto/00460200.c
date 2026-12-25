#include "../decomp.h"

/* draw/update handler: updates state counter and issues renderer draw calls */
GAME_FN(0x460200, THISCALL, void, Janken_DrawTurnChoice, (uint32_t self, uint32_t rd)) {
    uint32_t obj = rd;
    uint32_t flag;
    uint32_t *tmp_slot = (uint32_t *)((uint8_t *)guest_frame() + 0x30);
    uint32_t *rect = (uint32_t *)((uint8_t *)guest_frame() + 0x1c);
    int32_t v = FIELD(int32_t, self, 0xd8);
    int32_t state;
    uint32_t sub = self + 0x10;

    if (v < 0) flag = 0xffffffffu;
    else flag = (uint32_t)v ^ Duel_SetupSeat;

    state = FIELD(int32_t, self, 0xa0);

    if (state == 5) {
        int32_t ebp;
        int32_t a8;
        int32_t clamp;
        uint32_t idx;
        uint32_t idx2;
        uint32_t objptr;
        uint32_t tval;

        FIELD(int32_t, self, 0x9c) = 400;
        a8 = FIELD(int32_t, self, 0xa8);
        if (a8 < 0x80) {
            ebp = 0;
        } else {
            uint32_t ti = (uint32_t)(a8 - 0x100) & 0x1ffu;
            ebp = (int32_t)((uint32_t)GAME_VAR(int32_t, ADDR(Math_Cosines) + (int32_t)(ti * 4)) *
                            (uint32_t)FIELD(int32_t, self, 0xe4));
            ebp >>= 16;
        }

        tval = (uint32_t)FIELD(int32_t, self, 0xf4) -
               (uint32_t)FIELD(int32_t, self, 0xe4) + (uint32_t)ebp;
        CALL(Janken_DrawTurnFrame, self, obj, 0, FIELD(uint32_t, self, 0xec), tval, 0x100);

        clamp = 0xff;
        a8 = FIELD(int32_t, self, 0xa8);
        if (a8 <= 0xff) clamp = a8;

        *tmp_slot = 7;
        CALL_THIS(((uint32_t *)*(uint32_t *)FIELD(uint32_t, self, 0x60))[0],
                  FIELD(uint32_t, self, 0x60), tmp_slot);

        idx = *tmp_slot;
        CALL_THIS(((uint32_t *)*(uint32_t *)sub)[2], sub, idx, 0xffffffffu);

        idx2 = *tmp_slot;
        FIELD(uint32_t, FIELD(uint32_t, self, 0x38), idx2 * 4) = 0;
        objptr = FIELD(uint32_t, FIELD(uint32_t, self, 0x70), idx2 * 8 + 4);

        CALL_THIS(((uint32_t *)*(uint32_t *)obj)[6], obj, objptr,
                  FIELD(uint32_t, self, 0xec), FIELD(uint32_t, self, 0xf8),
                  (uint32_t)clamp, 0, 0, 0);

        CALL(Janken_DrawTurnFrame, self, obj, 1, FIELD(uint32_t, self, 0xec),
                  (uint32_t)FIELD(int32_t, self, 0x100) - (uint32_t)ebp, 0x100);
        return;
    }

    if (state == 6) {
        uint32_t idx;
        uint32_t idx2;
        uint32_t objptr;

        FIELD(int32_t, self, 0x9c) +=
            (int32_t)((uint32_t)(flag == 1) - (uint32_t)(flag == 0));

        CALL(Janken_DrawTurnFrame, self, obj, 0, FIELD(uint32_t, self, 0xec),
                  FIELD(uint32_t, self, 0xf4), 0x100);

        *tmp_slot = 7;
        CALL_THIS(((uint32_t *)*(uint32_t *)FIELD(uint32_t, self, 0x60))[0],
                  FIELD(uint32_t, self, 0x60), tmp_slot);

        idx = *tmp_slot;
        CALL_THIS(((uint32_t *)*(uint32_t *)sub)[2], sub, idx, 0xffffffffu);

        idx2 = *tmp_slot;
        FIELD(uint32_t, FIELD(uint32_t, self, 0x38), idx2 * 4) = 0;
        objptr = FIELD(uint32_t, FIELD(uint32_t, self, 0x70), idx2 * 8 + 4);

        CALL_THIS(((uint32_t *)*(uint32_t *)obj)[3], obj, objptr,
                  FIELD(uint32_t, self, 0xec), FIELD(uint32_t, self, 0xf8),
                  0, 0, 0);

        CALL(Janken_DrawTurnFrame, self, obj, 1, FIELD(uint32_t, self, 0xec),
                  FIELD(uint32_t, self, 0xfc), 0x100);
        return;
    }

    if (state != 7) return;

    {
        uint32_t zeroF = (flag == 0);
        int32_t a8;
        int32_t d;
        int32_t clamp;
        uint32_t idx;
        uint32_t idx2;
        uint32_t objptr;
        uint32_t p;
        uint32_t alpha;
        int32_t c;
        int32_t h;
        int32_t t;

        FIELD(int32_t, self, 0x9c) +=
            (int32_t)((uint32_t)(flag == 1) - zeroF);

        a8 = FIELD(int32_t, self, 0xa8);
        d = (int32_t)((uint32_t)a8 - 0x80u);
        if (d < 0) clamp = 0;
        else if (d > 0x80) clamp = 0x80;
        else clamp = d;

        rect[1] = FIELD(uint32_t, self, 0xf4);
        rect[0] = FIELD(uint32_t, self, 0xec);
        rect[3] = FIELD(uint32_t, self, 0x100);
        rect[2] = FIELD(uint32_t, self, 0xf0);

        CALL_THIS(((uint32_t *)*(uint32_t *)obj)[0x44 / 4], obj, rect);

        if (FIELD(int32_t, self, 0xa0) >= 6) {
            *tmp_slot = 0x29;
            CALL_THIS(((uint32_t *)*(uint32_t *)FIELD(uint32_t, self, 0x60))[0],
                      FIELD(uint32_t, self, 0x60), tmp_slot);

            idx = *tmp_slot;
            CALL_THIS(((uint32_t *)*(uint32_t *)sub)[2], sub, idx, 0xffffffffu);

            idx2 = *tmp_slot;
            FIELD(uint32_t, FIELD(uint32_t, self, 0x38), idx2 * 4) = 0;
            objptr = FIELD(uint32_t, FIELD(uint32_t, self, 0x70), idx2 * 8 + 4);

            CALL_THIS(((uint32_t *)*(uint32_t *)obj)[3], obj, objptr, 0xc8,
                      FIELD(uint32_t, self, 0xf8), 0, 0, 0);

            *tmp_slot = 0x2a;
            CALL_THIS(((uint32_t *)*(uint32_t *)FIELD(uint32_t, self, 0x60))[0],
                      FIELD(uint32_t, self, 0x60), tmp_slot);

            idx = *tmp_slot;
            CALL_THIS(((uint32_t *)*(uint32_t *)sub)[2], sub, idx, 0xffffffffu);

            idx2 = *tmp_slot;
            FIELD(uint32_t, FIELD(uint32_t, self, 0x38), idx2 * 4) = 0;
            objptr = FIELD(uint32_t, FIELD(uint32_t, self, 0x70), idx2 * 8 + 4);

            CALL_THIS(((uint32_t *)*(uint32_t *)obj)[3], obj, objptr, 0x226,
                      FIELD(uint32_t, self, 0xf8), 0, 0, 0);
        }

        a8 = FIELD(int32_t, self, 0xa8);
        if (a8 < 0x80) {
            uint32_t e = ((uint32_t)0x80 - (uint32_t)a8) << 1;

            *tmp_slot = 7;
            CALL_THIS(((uint32_t *)*(uint32_t *)FIELD(uint32_t, self, 0x60))[0],
                      FIELD(uint32_t, self, 0x60), tmp_slot);

            idx = *tmp_slot;
            CALL_THIS(((uint32_t *)*(uint32_t *)sub)[2], sub, idx, 0xffffffffu);

            idx2 = *tmp_slot;
            FIELD(uint32_t, FIELD(uint32_t, self, 0x38), idx2 * 4) = 0;
            objptr = FIELD(uint32_t, FIELD(uint32_t, self, 0x70), idx2 * 8 + 4);

            CALL_THIS(((uint32_t *)*(uint32_t *)obj)[6], obj, objptr,
                      FIELD(uint32_t, self, 0xec), FIELD(uint32_t, self, 0xf8),
                      e, 0, 0, 0);
        }

        a8 = FIELD(int32_t, self, 0xa8);
        p = flag ? FIELD(uint32_t, self, 0xf4) : FIELD(uint32_t, self, 0xfc);
        alpha = ((uint32_t)0x80 - (uint32_t)a8) << 1;

        CALL(Janken_DrawTurnFrame, self, obj, zeroF, FIELD(uint32_t, self, 0xec),
                  p, alpha);

        c = flag ? FIELD(int32_t, self, 0xfc) : FIELD(int32_t, self, 0xf4);
        h = FIELD(int32_t, self, 0xe4);
        h = h / 2;

        t = (int32_t)(((uint32_t)300 - (uint32_t)h - (uint32_t)c) *
                      (uint32_t)clamp);
        t = t / 128;

        CALL(Janken_DrawTurnFrame, self, obj, flag, FIELD(uint32_t, self, 0xec),
                  (uint32_t)t + (uint32_t)c, 0x100);
    }
}
