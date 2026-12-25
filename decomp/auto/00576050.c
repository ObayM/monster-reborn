#include "../decomp.h"

/* looks up an entry in one of the two card banks whose card id matches, and posts the event if found */
GAME_FN(0x576050, CDECLCALL, uint32_t, CardBank_FindAndPost, (uint32_t param_1, uint32_t param_2)) {
    uint32_t bank = param_1 & 1;
    uint8_t *bankbase = &GAME_VAR(uint8_t, Player_HandCount) + bank * 0xd44u;
    uint16_t hdr = *(uint16_t *)bankbase;
    if ((hdr & 0xff00u) == 0)
        return 0;
    uint32_t count = (uint32_t)(hdr >> 8);
    uint32_t *entries = (uint32_t *)(bankbase + 0x80c); /* Player_Deck */
    for (uint32_t i = 0; i < count; i++) {
        uint32_t e = entries[i];
        uint16_t id = (uint16_t)CALL(Card_Kind, e & 0xfff);
        if (id == (uint16_t)param_2) {
            uint32_t arg3 = ((uint32_t)(hdr & 0xff) << 8) | (bank | 0x16);
            uint32_t hi = (e >> 24) & 0x7f;
            uint32_t mid = (e >> 12) & 1;
            uint32_t cl = (hi << 1) + mid;
            uint32_t arg2 = (cl << 8) | (bank | 0x1a);
            CALL(Event_Post_5b9170, 0x8e, arg2, arg3, 0);
            return 1;
        }
    }
    return 0;
}
