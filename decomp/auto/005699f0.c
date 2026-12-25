#include "../decomp.h"

GAME_FN(0x5699f0, CDECLCALL, int32_t, Field_CountFaceUpExcept, (uint32_t player, uint32_t cardId, int32_t skip)) {
    int32_t count = 0;
    int32_t i;
    uint32_t t = CALL(Card_FromKind, cardId);
    uint16_t r = (uint16_t)CALL(Card_Type, t);
    if (r < 0x15) {
        uint8_t *p = (uint8_t *)(ADDR(Place_Flags) + (player & 1) * 0xd44);
        for (i = 0; i < 5; i++) {
            uint32_t v = FIELD(uint32_t, p, -6) & 0xfff;
            if (v != 0 && i != skip) {
                uint16_t id = (uint16_t)CALL(Card_Kind, v);
                if (id == (uint16_t)cardId && (*p & 2) != 0) {
                    count++;
                }
            }
            p += 0x90;
        }
        return count;
    }
    {
        uint8_t *p = (uint8_t *)(ADDR(SpellPlace_Flags) + (player & 1) * 0xd44);
        for (i = 5; i <= 10; i++) {
            uint32_t v = FIELD(uint32_t, p, -6) & 0xfff;
            if (v != 0 && i != skip) {
                uint16_t id = (uint16_t)CALL(Card_Kind, v);
                if (id == (uint16_t)cardId && (*p & 2) != 0 && (p[0x86] & 2) == 0) {
                    count++;
                }
            }
            p += 0x90;
        }
    }
    return count;
}
