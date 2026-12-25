#include "../decomp.h"

/* per-frame cursor check: calls the position getter, forwards to sub_41e3d0, and on the 4th repeated
   hover calls a method on this+0x3c with a value derived from GetField24 */
GAME_FN(0x44dbc0, THISCALL, void, sub_44dbc0, (uint32_t self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t obj, edi, cnt;
    uint16_t val, b;

    GAME_VAR(uint32_t, Cursor_CardObject) = 0;
    GAME_VAR(uint8_t, 0x5f2fe0) = 0;

    obj = FIELD(uint32_t, self, 0xc);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0x248), 4), obj + 0x248,
              (uint32_t *)(frame + 4), (uint32_t *)(frame + 8));

    obj = FIELD(uint32_t, self, 0x1308);
    if (obj != 0) {
        if ((CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x14), obj) & 0xff) != 0)
            goto after;
    }
    CALL(sub_41e3d0, self + 0x47c,
              *(uint32_t *)(frame + 4), *(uint32_t *)(frame + 8));
after:
    edi = GAME_VAR(uint32_t, Cursor_CardObject);
    if (edi == 0) return;

    if (*(uint32_t *)(frame + 4) == FIELD(uint32_t, self, 0x1318) &&
        *(uint32_t *)(frame + 8) == FIELD(uint32_t, self, 0x131c)) {
        cnt = FIELD(uint32_t, self, 0x1320);
        FIELD(uint32_t, self, 0x1320) = cnt + 1;
        if (cnt == 3) {
            uint16_t *p = (uint16_t *)CALL(GetField24_418b50, edi, (uint16_t *)(frame + 0));
            val = *p;
            *(uint16_t *)(frame + 0) = val;
            b = (uint8_t)val;
            if ((((GAME_VAR(uint8_t, Duel_Seats) ^ b) & 1) == 0 && (b & 0x3e) != 0x1a) ||
                (*(uint32_t *)(frame + 0) & 0x8000) != 0) {
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self, 0x3c), 0x24), self + 0x3c,
                          FIELD(uint32_t, edi, 0x10));
            } else {
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self, 0x3c), 0x24), self + 0x3c, 0);
            }
        }
    } else {
        FIELD(uint32_t, self, 0x1320) = 0;
    }
    FIELD(uint32_t, self, 0x1318) = *(uint32_t *)(frame + 4);
    FIELD(uint32_t, self, 0x131c) = *(uint32_t *)(frame + 8);
}
