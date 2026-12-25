#include "../decomp.h"

/* The Shallow Grave, Spear Cretin and Gilasaurus */
GAME_FN(0x5a9750, CDECLCALL, uint32_t, Ask_SummonFromGrave, (uint32_t a1, uint32_t a2, uint32_t a3)) {
    uint32_t state = ((uint32_t)GAME_VAR(uint16_t, Question_State)) >> 9;

    if (state != 0) {
        if (state != 1) {
            uint32_t *p = (uint32_t *)CALL(Table_GetEntry);
            uint32_t v = *p;
            GAME_VAR(uint16_t, Question_Result) = (uint16_t)v;
            GAME_VAR(uint16_t, Question_Result2) = (uint16_t)(v >> 16);
            return 1;
        }
        {
            uint32_t id = CALL(Card_Kind, a2) & 0xffff;
            CALL(Selection_Open, a1, 6, id, a3 & 0xffff);
        }
    } else {
        uint32_t bits = ((uint32_t)GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3;
        if ((bits >> (a1 & 31)) & 1) {
            CALL(Cpu_PickCard, a1, a2, a3);
            uint32_t *p = (uint32_t *)CALL(Table_GetEntry);
            uint32_t v = *p;
            GAME_VAR(uint16_t, Question_Result) = (uint16_t)v;
            GAME_VAR(uint16_t, Question_Result2) = (uint16_t)(v >> 16);
            return 1;
        }
        {
            uint32_t id = CALL(Card_Kind, a2) & 0xffff;
            uint32_t code;
            if (id == 0x45c) {
                code = 0xf0;
            } else if (id == 0x487) {
                code = 0xef;
            } else if (id == 0x5f0) {
                code = 0xf0;
            } else {
                return 1;
            }
            CALL(Dialog_SetText, code);
        }
    }

    {
        uint32_t old = (uint32_t)GAME_VAR(uint16_t, Question_State);
        uint32_t nv = ((old & 0xfe00) + 0x200) ^ (old & 0x1ff);
        GAME_VAR(uint16_t, Question_State) = (uint16_t)nv;
    }
    return 0;
}
