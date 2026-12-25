#include "../decomp.h"

/* per-slot (5 slots, 2 sides) update: validates the slot's id and sets flag bit 1 / clears bit 0 when Monster_CanChangePosition succeeds */
GAME_FN(0x5b09c0, CDECLCALL, void, sub_5b09c0, (uint32_t side)) {
    volatile uint16_t *p = (volatile uint16_t *)(Place_Flags + (side & 1) * 0xd44);
    int32_t i;
    for (i = 0; i < 5; i++, p = (volatile uint16_t *)((uint32_t)p + 0x90)) {
        uint32_t id = (uint32_t)*(volatile uint16_t *)((uint32_t)p - 6) & 0xfff;
        if (id == 0)
            continue;
        if ((*(volatile uint8_t *)p & 2) == 0) {
            if (CALL(Player_CanNormalSummon, side) == 0)
                continue;
            if ((*(volatile uint8_t *)p & 2) == 0) {
                if (CALL(Card_IsSpecial_567620, id, 0) != 0)
                    continue;
            }
        }
        if ((*(volatile uint8_t *)p & 1) == 0)
            continue;
        if (CALL(Monster_CanChangePosition, side, (uint32_t)i) == 0)
            continue;
        {
            uint32_t v = *p;
            v = (v & 0xfffe) | 2;
            *p = (uint16_t)v;
        }
    }
}
