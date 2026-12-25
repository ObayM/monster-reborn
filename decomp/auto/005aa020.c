#include "../decomp.h"

/* Painful Choice and Chosen One */
GAME_FN(0x5aa020, CDECLCALL, uint32_t, Ask_PickFromList, (uint32_t param1, uint32_t param2)) {
    uint32_t sel = ((uint32_t)GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3;
    if ((sel >> (param1 & 31)) & 1) {
        uint32_t id = CALL(Card_Kind, param2) & 0xffff;
        if (id == 0x439) {
            int32_t r = CALL(Rand_Range, 5);
            GAME_VAR(uint16_t, Question_Result) = *(uint16_t *)(Question_Arg2 + (uint32_t)r * 2);
            return 1;
        }
        if (id == 0x586) {
            int32_t r = CALL(Rand_Range, 3);
            GAME_VAR(uint16_t, Question_Result) = *(uint16_t *)(Question_Arg2 + (uint32_t)r * 2);
            return 1;
        }
        return 1;
    }
    {
        uint32_t step = (uint32_t)GAME_VAR(uint16_t, Question_State) >> 9;
        if (step == 0) {
            CALL(Dialog_SetText, 0xf6);
            uint32_t x = (uint32_t)GAME_VAR(uint16_t, Question_State);
            GAME_VAR(uint16_t, Question_State) = (uint16_t)(((x & 0xfe00u) + 0x200u) ^ (x & 0x1ffu));
            return 0;
        }
        if (step != 1) {
            uint32_t p = CALL(Table_GetEntry, 0);
            GAME_VAR(uint16_t, Question_Result) = (uint16_t)(*(uint16_t *)p & 0xfff);
            return 1;
        }
        uint32_t id = CALL(Card_Kind, param2) & 0xffff;
        if (id == 0x439) {
            uint32_t id2 = CALL(Card_Kind, param2) & 0xffff;
            CALL(Selection_Open, param1, 6, id2, 1);
        } else if (id == 0x586) {
            uint32_t id2 = CALL(Card_Kind, param2) & 0xffff;
            CALL(Selection_Open, param1, 0x29, id2, 0);
        }
        {
            uint32_t x = (uint32_t)GAME_VAR(uint16_t, Question_State);
            GAME_VAR(uint16_t, Question_State) = (uint16_t)(((x & 0xfe00u) + 0x200u) ^ (x & 0x1ffu));
        }
        return 0;
    }
}
