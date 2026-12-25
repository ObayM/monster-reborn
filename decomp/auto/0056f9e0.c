#include "../decomp.h"

GAME_FN(0x56f9e0, CDECLCALL, uint32_t, Monster_Attribute, (uint32_t param_1, int32_t param_2)) {
    uint32_t side = param_1 & 1;
    uint32_t base = (uint32_t)param_2 * 0x90 + side * 0xd44;
    uint32_t card = *(uint16_t *)(ADDR(Place_Card) + base) & 0xfff;
    uint32_t iVar7 = CALL(Monster_IgnoresSpells, param_1, param_2);
    uint32_t r;
    int32_t i;

    if ((uint16_t)card == 0) {
        return iVar7 & 0xffff0000;
    }
    r = CALL(Card_Attribute, card);
    if (param_2 < 5 && (*(uint8_t *)(ADDR(Place_Flags) + base) & 2) != 0) {
        if (*(uint16_t *)(ADDR(Place_LinkCount) + base) != 0) {
            uint8_t *p = (uint8_t *)(ADDR(Place_LinkKind) + base);
            i = 0;
            do {
                uint16_t w = *(uint16_t *)(p - 0x40);
                uint32_t s = w & 1;
                uint32_t idx = (w >> 8) & 0xff;
                uint32_t off = s * 0xd44 + idx * 0x90;
                if ((*p & 0xf) == 1
                    && (*(uint32_t *)(ADDR(Place_Card) + off) & 0xfff) != 0
                    && (*(uint8_t *)(ADDR(Place_State) + off) & 0x20) == 0
                    && (Duel_Flags & 0x10000) == 0
                    && (Duel_Flags & 0x10) == 0
                    && (iVar7 == 0
                        || (uint16_t)CALL(Card_Type, *(uint16_t *)(ADDR(Place_Card) + off) & 0xfff) == 0x15)
                    && (uint16_t)CALL(Card_Kind, *(uint16_t *)(ADDR(Place_Card) + off) & 0xfff) == 0x5a8) {
                    r = (r & 0xffff0000) | *(uint16_t *)(ADDR(Place_Value) + off);
                }
                i++;
                p += 2;
            } while (i < (int32_t)*(uint16_t *)(ADDR(Place_LinkCount) + base));
        }
    }
    return r;
}
