#include "../decomp.h"

/* dispatch a phase-specific action and return its result code */
GAME_FN(0x58ac10, CDECLCALL, uint16_t, sub_58ac10, (uint8_t *p)) {
    uint32_t idx, flag, r, obj, chk, uvar4, bit, arg;
    uint16_t w0, w2;
    int32_t sres;

    CALL(Table_GetEntry);

    if (FIELD(uint8_t, p, 4) & 4u) return 0u;

    idx = (uint32_t)GAME_VAR(uint8_t, Ask_RunStep) - 0x7bu;
    if (idx > 5u) return 0u;

    switch (idx) {
    case 0:
        w2 = FIELD(uint16_t, p, 2);
        arg = (((uint32_t)w2 << 15) & 0xffffu) | 0x60u;
        CALL(Event_Post, arg, 0u, 0u, 0u);
        return 100u;

    case 1:
        bit = (uint32_t)(FIELD(uint8_t, p, 2) & 1u);
        r = CALL(Table_GetEntry);
        flag = (uint32_t)(FIELD(uint8_t, p, 2) & 1u);
        CALL(Summon_Special, flag, r, 1u, 0u, 0u, 0xdu, bit);
        return 0x7bu;

    case 2:
        return 0x7cu;

    case 3:
        w0 = FIELD(uint16_t, p, 0);
        r = CALL(Card_Kind, (uint32_t)w0);
        flag = (uint32_t)(FIELD(uint8_t, p, 2) & 1u);
        CALL(Selection_Open, flag, 6u, r & 0xffffu, 0u);
        return 0x7du;

    case 4:
        return (GAME_VAR(uint16_t, Dialog_Answer) != 0u) ? 0x7eu : 0u;

    case 5:
        flag = (uint32_t)(FIELD(uint8_t, p, 2) & 1u);
        r = CALL(Field_CountFreeZones, flag);
        if (r == 0u) return 0u;

        flag = (uint32_t)(FIELD(uint8_t, p, 2) & 1u);
        r = CALL(Player_CanSpecialSummon, flag);
        if (r == 0u) return 0u;

        w0 = FIELD(uint16_t, p, 0);
        obj = CALL(Card_Kind, (uint32_t)w0);
        flag = (uint32_t)(FIELD(uint8_t, p, 2) & 1u);
        chk = CALL(Selection_Build, flag, obj, 0u);

        if (chk != 0u) {
            w2 = FIELD(uint16_t, p, 2);
            uvar4 = (chk & 0xffff0000u) | (uint32_t)(w2 & 1u);
            bit = (((GAME_VAR(uint32_t, Duel_Seats) >> 1) & 3u) >> (uvar4 & 31u)) & 1u;
            if (bit == 0u) {
                CALL(Dialog_SetText, 0x2fu);
                CALL(Dialog_SetKind, 1u, 0u);
                return 0x7fu;
            }

            flag = (uint32_t)(FIELD(uint16_t, p, 2) & 1u);
            w0 = FIELD(uint16_t, p, 0);
            r = CALL(Cpu_PickCard, flag, (uint32_t)w0, 0u);
            sres = (int32_t)r;
            return (sres < 0) ? 0u : 0x7du;
        } else {
            flag = (uint32_t)(FIELD(uint8_t, p, 2) & 1u);
            bit = (((GAME_VAR(uint32_t, Duel_Seats) >> 1) & 3u) >> flag) & 1u;
            if (bit == 0u) {
                CALL(Dialog_SetText, 0x15u);
            }
            return 1u;
        }

    default:
        return 0u;
    }
}
