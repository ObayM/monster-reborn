#include "../decomp.h"

/* dispatches on a global state byte and a flag word, returning a state/status id */
GAME_FN(0x58f1a0, CDECLCALL, uint16_t, sub_58f1a0, (uint32_t param))
{
    uint32_t eax;
    uint16_t h;
    uint32_t v;
    eax = CALL(Table_GetEntry);
    h = *(uint16_t *)(param + 4);
    eax = (eax & 0xffff0000u) | (uint32_t)h;
    if (eax & 4u)
        return eax & 0xffff0000u;
    v = (uint32_t)GAME_VAR(uint8_t, Ask_RunStep) - 0x7cu;
    if (v > 4u)
        return eax & 0xffff0000u;
    switch (v) {
    case 0: {
        uint32_t w = (uint32_t)*(uint16_t *)(param + 2);
        uint32_t arg = (((w << 15) & 0xffffu) | 0x60u);
        CALL(Event_Post, arg, 0, 0, 0);
        return 100;
    }
    case 1:
    case 2: {
        uint32_t bit = (uint32_t)*(uint8_t *)(param + 2) & 1u;
        uint32_t u = CALL(Table_GetEntry);
        CALL(Summon_SpecialAsk, bit, u, 1, 0, 0xd, bit);
        return 0x7c;
    }
    case 3: {
        uint32_t bit = (uint32_t)*(uint8_t *)(param + 2) & 1u;
        CALL(Selection_Open, bit, 6, 0x526, (uint32_t)*(uint16_t *)(param + 6));
        return 0x7e;
    }
    case 4: {
        uint32_t bit;
        if (((uint32_t)h & 0xe000u) != 0x2000u)
            return eax & 0xffff0000u;
        bit = (uint32_t)*(uint8_t *)(param + 2) & 1u;
        eax = CALL(Player_CanSpecialSummon, bit);
        if (eax == 0)
            return 0;
        eax = CALL(Field_CountFreeZones, bit);
        if (eax == 0)
            return 0;
        eax = CALL(Selection_Build, bit, 0x526, (uint32_t)*(uint16_t *)(param + 6));
        if (eax == 0)
            return 0;
        CALL(Dialog_SetText, 0x30);
        return 0x7f;
    }
    }
    return eax & 0xffff0000u;
}
