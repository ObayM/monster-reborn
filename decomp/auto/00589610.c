#include "../decomp.h"

static uint32_t Value_589610(uint8_t *p) {
    return *(volatile uint16_t *)(p + 0);
}

static uint32_t FlagBit_589610(uint8_t *p) {
    return (uint32_t)(*(volatile uint8_t *)(p + 2) & 1u);
}

static int CheckCond_589610(uint8_t *p) {
    uint8_t al = GAME_VAR(volatile uint8_t, Duel_Seats);
    uint32_t ax;

    al >>= 1;
    ax = (uint32_t)al & 3u;
    if (FlagBit_589610(p) != 0)
        ax >>= 1;
    return (((uint8_t)(~ax)) & 1u) != 0;
}

/* dispatches a state-driven command according to the packed flags and current mode */
GAME_FN(0x589610, CDECLCALL, uint16_t, sub_589610, (uint8_t *p)) {
    uint16_t flags = *(volatile uint16_t *)(p + 2);
    uint32_t t;
    uint32_t u;

    if ((flags & 0x3000) != 0x2000) {
        CALL(Dispatch_579790, (uint32_t)(flags & 1), Value_589610(p), 3);
        if (CheckCond_589610(p))
            CALL(Dialog_SetText, 0xa2);
        return 0;
    }

    switch (GAME_VAR(uint8_t, Ask_RunStep)) {
    case 0x7c:
        t = ((uint32_t)flags << 15) | 0x60;
        CALL(Event_Post, t, 0, 0, 0);
        return 0;

    case 0x7e:
        t = CALL(Table_GetEntry);
        CALL(Summon_SpecialAsk, FlagBit_589610(p), t, 1, 0, 0xd, (uint32_t)(flags & 1));
        return 0x7d;

    case 0x7f:
        t = CALL(Card_Kind, Value_589610(p)) & 0xffff;
        CALL(Selection_Open, FlagBit_589610(p), 6, t, 0);
        return 0x7e;

    case 0x80:
        t = CALL(Player_CanSpecialSummon, (uint32_t)(flags & 1));
        if (t != 0) {
            t = CALL(Field_CountFreeZones, FlagBit_589610(p));
            if (t != 0) {
                u = CALL(Card_Kind, Value_589610(p));
                t = CALL(Selection_Build, FlagBit_589610(p), u, 0);
                if (t != 0) {
                    u = CALL(Card_Kind, (t & 0xffff0000u) | Value_589610(p)) & 0xffff;
                    CALL(Player_DropMark, FlagBit_589610(p), u, 0);
                    if (CheckCond_589610(p))
                        CALL(Dialog_SetText, 0x30);
                    return 0x7f;
                }
            }
        }
        return 0;

    default:
        return 0;
    }
}
