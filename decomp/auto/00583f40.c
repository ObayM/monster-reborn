#include "../decomp.h"

/* Reads a card's state and per-mode trigger, dispatching the corresponding game event and returning its status code. */
GAME_FN(0x583f40, CDECLCALL, uint32_t, sub_583f40, (uint8_t *self)) {
    uint32_t w1 = (uint32_t)FIELD(uint16_t, self, 2);
    uint32_t uVar5 = ((w1 >> 14) & 1u) ^ (w1 & 1u);
    uint32_t card = CALL(Card_Kind, (uint32_t)FIELD(uint16_t, self, 0)) & 0xffffu;
    uint32_t target;
    uint32_t mode;

    if (card == 0x51u) {
        target = 0x2e5u;
    } else if (card == 0x186u) {
        target = 0x187u;
    } else if (card == 0x28bu) {
        target = 0x170u;
    } else {
        target = (uint32_t)(uintptr_t)self;
    }

    if ((FIELD(uint8_t, self, 4) & 4u) != 0u) {
        return target & 0xffff0000u;
    }

    mode = (uint32_t)GAME_VAR(uint8_t, Ask_RunStep);
    if (mode == 0x7eu) {
        uint32_t p1 = (uVar5 != 0u ? 0x8000u : 0u) | 0x60u;
        uint32_t r = CALL(Event_Post, p1, 0u, 0u, 0u);
        return r & 0xffff0000u;
    }
    if (mode == 0x7fu) {
        uint32_t uVar4 = CALL(Card_FromKind, target);
        uint32_t r;
        (void)CALL(Table_FindAndCopy, uVar5, uVar4, 0xa55c90u);
        r = CALL(Summon_SpecialAsk, uVar5, 0xa55c90u, 1u, 1u, 0xdu, uVar5);
        return (r & 0xffff0000u) | 0x7eu;
    }
    if (mode == 0x80u) {
        uint32_t r;
        if (CALL(Deck_CountKind, uVar5, target) == 0u) {
            return 0u;
        }
        if (CALL(Player_CanSpecialSummon, uVar5) == 0u) {
            return 0u;
        }
        r = CALL(Field_CountFreeZones, uVar5);
        return (r != 0u) ? 0x7fu : 0u;
    }

    return target & 0xffff0000u;
}
