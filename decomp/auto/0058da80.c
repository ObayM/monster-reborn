#include "../decomp.h"

/* validates an object of a 16-bit field packed table against the current mode and posts the
   corresponding game event; returns a 16-bit status (0, 0x0a or 0x7f) */
GAME_FN(0x58da80, CDECLCALL, uint16_t, sub_58da80, (void *param_1)) {
    uint8_t *p = (uint8_t *)param_1;
    uint32_t v;
    uint32_t val;
    uint8_t mode;

    if ((FIELD(uint8_t, p, 4) & 4) != 0)
        return 0;

    v = FIELD(uint16_t, p, 2);
    val = GAME_VAR(uint32_t, Place_Card + ((v >> 1) & 0x1f) * 0x90u + (v & 1) * 0xd44u);
    if ((uint16_t)(val & 0xfff) != FIELD(uint16_t, p, 0))
        return 0;

    mode = GAME_VAR(uint8_t, Ask_RunStep);

    if (mode == 0x7f) {
        uint32_t r = CALL(Rand_Range, 2);
        uint32_t arg1 = (((r & 0xffff0000u) | v) << 15) | 0xe0u;
        uint32_t arg2 = (uint32_t)GAME_VAR(uint16_t, Dialog_Answer);
        uint32_t arg4 = (v >> 1) & 0x1f;

        CALL(Event_Post, arg1, arg2, r, arg4);

        if (r == (uint32_t)GAME_VAR(uint16_t, Dialog_Answer)) {
            uint32_t a1 = v & 1;
            uint32_t a2 = (((v >> 1) & 0x1f) << 8) | (v & 1);
            uint32_t a3 = (uint32_t)FIELD(uint16_t, p, 0x10);
            CALL(Event_Post_Flag, a1, a2, a3, 6);
        }
        return 0x0a;
    }

    if (mode == 0x80) {
        uint32_t bit;
        uint32_t f10;
        uint32_t g;

        if ((v & 0xfc0) != 0x480)
            return 0;
        bit = v & 1;
        f10 = (uint32_t)FIELD(uint8_t, p, 0x10);
        if (f10 == bit)
            return 0;

        g = (uint32_t)GAME_VAR(uint8_t, Duel_Seats);
        g = ((g >> 1) & 3) >> bit;
        if (g & 1) {
            uint32_t r = CALL(Rand_Range, 2);
            GAME_VAR(uint16_t, Dialog_Answer) = (uint16_t)r;
        } else {
            CALL(Dialog_SetText, 0x38);
            CALL(Dialog_SetKind, 7, 0);
        }
        return 0x7f;
    }

    return 0;
}
