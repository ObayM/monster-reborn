#include "../decomp.h"

/* counts a player's cards in a field range that match a card id and have flag bit 1 set, skipping index `skip` */
GAME_FN(0x5699f0, CDECLCALL, int32_t, Card_CountMatching, (uint32_t player, uint32_t cardId, int32_t skip)) {
    int32_t count = 0;
    int32_t i;
    uint32_t t = CALL(Card_GetIntID, cardId);
    uint16_t r = (uint16_t)CALL(Bits_Get20, t);
    if (r < 0x15) {
        uint8_t *p = (uint8_t *)(0xa55d7a + (player & 1) * 0xd44);
        for (i = 0; i < 5; i++) {
            uint32_t v = FIELD(uint32_t, p, -6) & 0xfff;
            if (v != 0 && i != skip) {
                uint16_t id = (uint16_t)CALL(Card_GetId, v);
                if (id == (uint16_t)cardId && (*p & 2) != 0) {
                    count++;
                }
            }
            p += 0x90;
        }
        return count;
    }
    {
        uint8_t *p = (uint8_t *)(0xa5604a + (player & 1) * 0xd44);
        for (i = 5; i <= 10; i++) {
            uint32_t v = FIELD(uint32_t, p, -6) & 0xfff;
            if (v != 0 && i != skip) {
                uint16_t id = (uint16_t)CALL(Card_GetId, v);
                if (id == (uint16_t)cardId && (*p & 2) != 0 && (p[0x86] & 2) == 0) {
                    count++;
                }
            }
            p += 0x90;
        }
    }
    return count;
}
