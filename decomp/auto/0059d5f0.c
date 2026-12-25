#include "../decomp.h"

/* scans slots 5..9 of both sides for card id 0x519 and triggers its effect when the flag bits allow */
GAME_FN(0x59d5f0, CDECLCALL, uint32_t, sub_59d5f0, (void)) {
    uint32_t result = 0;
    uint32_t side;
    for (side = 0; (int32_t)side < 2; side++) {
        uint32_t who = (GAME_VAR(uint8_t, Duel_Phase) & 1) ^ side;
        uint32_t i;
        uint8_t *p = (uint8_t *)SpellPlace_State + (who & 1) * 0x351 * 4;
        for (i = 5; (int32_t)i < 10; i++) {
            uint32_t card = FIELD(uint32_t, p, -0x8c) & 0xfff;
            uint16_t id = (uint16_t)CALL(Card_Kind, card);
            if (id == 0x519 && FIELD(uint16_t, p, -0x84) != 0) {
                uint32_t arg = (who != 0 ? 0x8000u : 0u) | 0x88u;
                CALL(Event_Post, arg, i, 0, 0);
                {
                    uint32_t v = FIELD(uint32_t, p, 0);
                    uint32_t b = FIELD(uint8_t, p, -0x86);
                    if (((b >> 1) & ~(v >> 5) & ~(v >> 1) & 1) != 0) {
                        CALL(Event_ShowEffect, who, card, i);
                        CALL(Player_GainLife, who, 500);
                        result = 1;
                    }
                }
            }
            p += 0x90;
        }
    }
    return result;
}
