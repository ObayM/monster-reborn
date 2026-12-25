#include "../decomp.h"

/* posts a card-related event depending on the global mode at 0xa55c8a and the low bit of the word at param+2 */
GAME_FN(0x5892d0, CDECLCALL, uint16_t, sub_5892d0, (uint8_t *param)) {
    uint32_t mode = GAME_VAR(uint8_t, 0xa55c8a);

    if (mode == 0x64) {
        /* 16-bit shift: only bit0 of the word survives, into bit15 */
        uint32_t word = FIELD(uint16_t, param, 2);
        CALL(Event_Post_5b9170, ((word & 1) << 15) | 0x60, 0, 0, 0);
        return 1;
    }

    if (mode != 0x80)
        return 0;

    {
        uint32_t idx = FIELD(uint8_t, param, 2) & 1;
        if (CALL(CardBank_FindAndPost, idx, 0x3eb) != 0) {
            uint32_t word = FIELD(uint16_t, param, 2);
            uint32_t tableVal = GAME_VAR(uint8_t, Player_HandCount + idx * 0xd44);
            /* 32-bit shift: the whole 16-bit word goes into bits 15..30 */
            CALL(Event_Post_5b9170, (word << 15) | 0x1f, 0x3eb, tableVal, 0);
            return 100;
        }
    }

    {
        uint32_t idx = FIELD(uint8_t, param, 2) & 1;
        if (CALL(CardBank_FindAndPost, idx, 0x40a) != 0) {
            uint32_t word = FIELD(uint16_t, param, 2);
            uint32_t tableVal = GAME_VAR(uint8_t, Player_HandCount + idx * 0xd44);
            CALL(Event_Post_5b9170, (word << 15) | 0x1f, 0x40a, tableVal, 0);
            return 100;
        }
    }

    {
        uint32_t idx = FIELD(uint8_t, param, 2) & 1;
        uint32_t v = ((GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3) >> idx;
        if ((~v & 1) != 0)
            CALL(sub_5bf800, 0x15);
    }

    return 100;
}
