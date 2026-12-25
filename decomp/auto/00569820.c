#include "../decomp.h"

GAME_FN(0x569820, CDECLCALL, int32_t, Field_CountActiveExcept, (uint32_t player, uint32_t cardKey, int32_t skip)) {
    int32_t count = 0;
    int32_t i;
    uint32_t a = player & 1;
    uint32_t id = CALL(Card_FromKind, cardKey);
    uint16_t kind = (uint16_t)CALL(Card_Type, id);
    uint8_t *p;

    if (kind < 0x15) {
        p = (uint8_t *)(Place_Card + a * 0xd44);
        for (i = 0; i < 5; i++, p += 0x90) {
            uint32_t v = *(uint32_t *)p;
            uint32_t cid = v & 0xfff;
            if (cid != 0 && i != skip) {
                uint16_t r = (uint16_t)CALL(Card_Kind, cid);
                if (r == (uint16_t)cardKey) {
                    uint32_t d = *(uint32_t *)(p + 0x8c);
                    uint32_t b = p[6];
                    if ((((b >> 1) & ~(d >> 5) & ~(d >> 1)) & 1) != 0) {
                        uint32_t mask = GAME_VAR(uint32_t, Place_Leaving);
                        if (((1u << (((player << 4) + (uint32_t)i) & 31)) & mask) == 0) {
                            uint32_t w = *(uint32_t *)p;
                            uint32_t arg = ((w >> 12) & 1) + ((w >> 24) & 0x7f) * 2;
                            if (CALL(Card_IsProhibited, cid, arg) == 0)
                                count++;
                        }
                    }
                }
            }
        }
        return count;
    }

    p = (uint8_t *)(SpellPlace_Card + a * 0xd44);
    for (i = 5; i <= 10; i++, p += 0x90) {
        uint32_t v = *(uint32_t *)p;
        uint32_t cid = v & 0xfff;
        if (cid != 0 && i != skip) {
            uint16_t r = (uint16_t)CALL(Card_Kind, cid);
            if (r == (uint16_t)cardKey) {
                uint32_t d = *(uint32_t *)(p + 0x8c);
                uint32_t b = p[6];
                if ((((b >> 1) & ~(d >> 5) & ~(d >> 1)) & 1) != 0) {
                    uint32_t w = *(uint32_t *)p;
                    uint32_t arg = ((w >> 12) & 1) + ((w >> 24) & 0x7f) * 2;
                    if (CALL(Card_IsProhibited, cid, arg) == 0)
                        count++;
                }
            }
        }
    }
    return count;
}
