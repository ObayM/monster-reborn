#include "../decomp.h"

GAME_FN(0x56d8d0, CDECLCALL, uint32_t, Place_CountAttachedBy,
        (uint32_t side, uint32_t idx, uint32_t cardParam, uint32_t matchByte))
{
    uint32_t count = 0;
    uint32_t bits = CALL(Card_Type, CALL(Card_FromKind, cardParam));

    if ((uint16_t)bits == 0x16 && CALL(Monster_IgnoresSpells, side, idx) != 0)
        return 0;

    uint32_t region = idx * 0x90 + (side & 1) * 0xd44;
    uint32_t i = 0;
    while (i < (uint32_t)*(uint16_t *)(ADDR(Place_LinkCount) + region)) {
        uint8_t kind = *(uint8_t *)(ADDR(Place_LinkKind) + region + i * 2) & 0xf;
        if (kind == 1 || kind == 2 || kind == 6 || kind == 7 || kind == 8) {
            uint16_t w = *(uint16_t *)(ADDR(Place_LinkFrom) + region + i * 2);
            uint32_t lo = w & 0xff;
            uint32_t hi = w >> 8;
            uint32_t off = hi * 0x90 + (lo & 1) * 0xd44;
            uint32_t id = *(uint16_t *)(ADDR(Place_Card) + off) & 0xfff;
            if (lo == matchByte && (*(uint8_t *)(ADDR(Place_State) + off) & 0x20) == 0) {
                uint32_t got = CALL(Card_Kind, id);
                if ((uint16_t)got == (uint16_t)cardParam)
                    count++;
            }
        }
        i++;
    }
    return count;
}
