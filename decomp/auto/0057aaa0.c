#include "../decomp.h"

/* checks a per-state table and card id to see if the condition matching the encoded state byte param_2 holds for card *param_1 */
GAME_FN(0x57aaa0, CDECLCALL, uint32_t, sub_57aaa0, (uint16_t *param_1, uint32_t param_2)) {
    uint16_t card = *param_1;
    uint32_t lo = param_2 & 0xff;
    uint32_t hi = (param_2 >> 8) & 0xff;
    uint32_t r = CALL(Monster_Race, lo, hi);
    /* original spills the call result over its dead first-argument stack slot */
    *(uint32_t *)((uint8_t *)guest_frame() + 0x14) = r;
    uint16_t s = (uint16_t)r;

    if (hi < 5) {
        uint32_t off = hi * 0x90 + (lo & 1) * 0xd44;
        if ((*(uint32_t *)((uint8_t *)Place_Card + off) & 0xfff) != 0
            && CALL(Monster_IgnoresSpells, lo, hi) == 0
            && (*(uint8_t *)((uint8_t *)Place_Flags + off) & 2) != 0) {
            uint32_t id = CALL(Card_Kind, (uint32_t)card) & 0xffff;
            if (id > 0x296) {
                if (id == 0x297) return s == 8;
                if (id == 0x40c) return s == 0x12;
                if (id == 0x40d) return s == 3;
                return 0;
            }
            if (id == 0x296) return s == 6;
            switch (id) {
            case 0x28c: return s == 0xf;
            case 0x28f: return (int32_t)CALL(Monster_CountEquips, lo, hi) > 0;
            case 0x293: return s == 7;
            case 0x295: return s == 10;
            default: return 0;
            }
        }
    }
    return 0;
}
