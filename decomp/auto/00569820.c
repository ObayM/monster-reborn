#include "../decomp.h"

/* counts matching monster-zone entries for a player that pass flag checks and for which 0x56b440 returns 0 */
GAME_FN(0x569820, CDECLCALL, int32_t, sub_569820_569820, (uint32_t player, uint32_t cardKey, int32_t skip)) {
    int32_t count = 0;
    int32_t i;
    uint32_t a = player & 1;
    uint32_t id = CALL_CDECL(0x402460, cardKey);
    uint16_t kind = (uint16_t)CALL_CDECL(0x4025d0, id);
    uint8_t *p;

    if (kind < 0x15) {
        p = (uint8_t *)(0xa55d74 + a * 0xd44);
        for (i = 0; i < 5; i++, p += 0x90) {
            uint32_t v = *(uint32_t *)p;
            uint32_t cid = v & 0xfff;
            if (cid != 0 && i != skip) {
                uint16_t r = (uint16_t)CALL_CDECL(0x4022e0, cid);
                if (r == (uint16_t)cardKey) {
                    uint32_t d = *(uint32_t *)(p + 0x8c);
                    uint32_t b = p[6];
                    if ((((b >> 1) & ~(d >> 5) & ~(d >> 1)) & 1) != 0) {
                        uint32_t mask = GAME_VAR(uint32_t, 0xa577f0);
                        if (((1u << (((player << 4) + (uint32_t)i) & 31)) & mask) == 0) {
                            uint32_t w = *(uint32_t *)p;
                            uint32_t arg = ((w >> 12) & 1) + ((w >> 24) & 0x7f) * 2;
                            if (CALL_CDECL(0x56b440, cid, arg) == 0)
                                count++;
                        }
                    }
                }
            }
        }
        return count;
    }

    p = (uint8_t *)(0xa56044 + a * 0xd44);
    for (i = 5; i <= 10; i++, p += 0x90) {
        uint32_t v = *(uint32_t *)p;
        uint32_t cid = v & 0xfff;
        if (cid != 0 && i != skip) {
            uint16_t r = (uint16_t)CALL_CDECL(0x4022e0, cid);
            if (r == (uint16_t)cardKey) {
                uint32_t d = *(uint32_t *)(p + 0x8c);
                uint32_t b = p[6];
                if ((((b >> 1) & ~(d >> 5) & ~(d >> 1)) & 1) != 0) {
                    uint32_t w = *(uint32_t *)p;
                    uint32_t arg = ((w >> 12) & 1) + ((w >> 24) & 0x7f) * 2;
                    if (CALL_CDECL(0x56b440, cid, arg) == 0)
                        count++;
                }
            }
        }
    }
    return count;
}
