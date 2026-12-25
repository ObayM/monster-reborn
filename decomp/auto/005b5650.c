#include "../decomp.h"

/* scans the 0x5dd4c0 condition table and runs the first matching entry's predicate
   against a copy of the 20-byte input record; stores the matched code on success */
GAME_FN(0x5b5650, CDECLCALL, uint32_t, CardCondition_FindMatch, (uint8_t *in)) {
    uint32_t sel = (uint32_t)(in[2] & 1);

    uint8_t *buf = (uint8_t *)guest_frame() + 0xc;
    for (uint32_t i = 0; i < 20; i++)
        buf[i] = in[i];

    if ((sel ? GAME_VAR(uint16_t, 0xa56aa8) : GAME_VAR(uint16_t, 0xa55d64)) <= 0x7d0u)
        return 0;
    if (*(uint16_t *)0x5dd4c0u == 0x443u)
        return 0;

    uint8_t *entry = (uint8_t *)0x5dd4c0u;
    for (;;) {
        uint16_t id = *(uint16_t *)entry;
        uint32_t v = CALL(Card_GetIntID, (uint32_t)id);
        *(uint16_t *)buf = (uint16_t)v;
        uint32_t kind = CALL(Bits_Get20, *(uint32_t *)buf);
        if ((uint16_t)kind == 0x16u) {
            uint32_t cardId = CALL(Card_GetId, *(uint32_t *)buf);
            uint32_t player = 1u - (uint32_t)(in[2] & 1);
            int32_t count = (int32_t)CALL(Player_CountCardsWithId_56cbd0, player, cardId);
            if (count != 0) {
                uint32_t fn = *(uint32_t *)(entry + 4);
                uint32_t ok = CALL_CDECL(fn, buf, 0u);
                if (ok != 0) {
                    GAME_VAR(uint16_t, 0xa579a4) = *(uint16_t *)buf;
                    return 1;
                }
            }
        }
        entry += 8;
        if (*(uint16_t *)entry == 0x443u)
            break;
    }
    return 0;
}
