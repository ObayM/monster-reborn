#include "../decomp.h"

GAME_FN(0x570790, CDECLCALL, void, Card_TakeAway, (uint32_t p1, uint32_t p2, int32_t p3)) {
    uint32_t r = CALL(Card_At, p1, p2, p3);
    int32_t idx;
    uint32_t v;
    uint32_t addr;

    switch (p2) {
    case 0xb:
        CALL(Hand_EmptySlot, p1, p3);
        CALL(Hand_CloseGaps, p1);
        return;
    case 0xc:
        CALL(Fusion_RemoveCard, p1, r);
        return;
    case 0xd:
        CALL(Deck_RemoveCard, p1, r);
        return;
    case 0xe:
        CALL(Grave_RemoveCard, p1, r);
        CALL(Prohibition_ForgetCard, r);
        return;
    case 0xf:
        CALL(Banished_RemoveCard, p1, r);
        return;
    default:
        break;
    }

    idx = (int32_t)(p2 + (uint32_t)p3);
    if (idx <= 0xa) {
        CALL(Place_DropLinks, p1, idx);
        addr = Place_Card + (uint32_t)idx * 0x90 + (p1 & 1) * 0xd44;
        CALL(MemZero, addr, 0x90);
        GAME_VAR(uint32_t, Place_Leaving) = GAME_VAR(uint32_t, Place_Leaving) &
            ~(1u << (((p1 << 4) + p2 + (uint32_t)p3) & 31));
        return;
    }

    v = GAME_VAR(uint32_t, Battle_State) & 0xffff;
    if (p1 == (v & 1) && p2 == ((v >> 8) & 7)) {
        addr = Battle_AttackerCard;
    } else {
        addr = Battle_TargetCard;
    }
    CALL(MemZero, addr, 0x90);
}
