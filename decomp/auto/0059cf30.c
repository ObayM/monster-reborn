#include "../decomp.h"

/* scans slots 5..9 of both sides for card id 0x40e and fires the effect when its flag bits allow it */
GAME_FN(0x59cf30, CDECLCALL, uint32_t, sub_59cf30, (void)) {
    uint32_t result = 0;
    uint32_t n = 0;
    do {
        uint32_t side = n ^ (GAME_VAR(uint8_t, Duel_Phase) & 1);
        uint32_t ebx = 5;
        uint8_t *p = (uint8_t *)(SpellPlace_State + (side & 1) * 0xd44);
        do {
            uint32_t idx = FIELD(uint32_t, p, -0x8c) & 0xfff;
            uint16_t id = (uint16_t)CALL(Card_Kind, idx);
            if (id == 0x40e && FIELD(uint16_t, p, -0x84) != 0) {
                uint32_t a = (side != 0) ? 0x8000u : 0u;
                a = (a & ~0xffu) | ((a & 0xff) | 0x88);
                CALL(Event_Post, a, ebx, 0, 0);
                uint32_t v = FIELD(uint32_t, p, 0);
                uint32_t b = FIELD(uint8_t, p, -0x86);
                if (((b >> 1) & ~(v >> 5) & ~(v >> 1) & 1) != 0) {
                    CALL(Event_ShowEffect, side, idx, ebx);
                    CALL(Player_TakeDamage, 1 - side, (uint32_t)FIELD(uint16_t, p, -0x84) * 500);
                    result = 1;
                }
            }
            ebx++;
            p += 0x90;
        } while ((int32_t)ebx < 10);
        n++;
    } while ((int32_t)n < 2);
    return result;
}
