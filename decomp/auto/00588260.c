#include "../decomp.h"

/* advances the per-side state machine and trims its table-backed count */
GAME_FN(0x588260, CDECLCALL, uint32_t, sub_588260, (uint8_t *p))
{
    uint32_t side = (uint32_t)(p[6] & 1u);
    uint16_t w;
    uint32_t low, high;
    uint8_t *countTable;
    uint32_t *entryTable;

    if ((p[4] & 4u) != 0)
        return ((uint32_t)p) & 0xffff0000u;

    w = GAME_VAR(uint16_t, Ask_RunStep);
    low = (uint32_t)(w & 0xffu);
    high = (uint32_t)(w >> 8);

    countTable = &GAME_VAR(uint8_t, Player_HandCount);
    entryTable = &GAME_VAR(uint32_t, Player_Hand);

    if (low == 0x7fu) {
        uint32_t byteOffset = side * 0xd44u;
        int32_t firstCount = (int32_t)(uint32_t)countTable[byteOffset];
        int32_t remaining = firstCount - (int32_t)high;
        int32_t found = 0;

        if (firstCount > 0) {
            uint32_t *entry = entryTable + side * 0x351u;
            int32_t i = 0;

            do {
                uint32_t r = CALL(Hand_IsParasite, side, (uint32_t)entry);
                if (r != 0)
                    found++;
                entry++;
                i++;
            } while (i < (int32_t)(uint32_t)countTable[byteOffset]);
        }

        remaining--;
        if (found > 1)
            remaining += 1 - found;

        if (remaining > 0) {
            uint32_t r = CALL(Question_Discard, side, (uint32_t)remaining, 0u, 0u);
            return (r & 0xffff0000u) | 0x7eu;
        }
        return 0x7eu;
    }

    if (low == 0x80u) {
        uint32_t cnt = (uint32_t)countTable[side * 0xd44u];
        uint32_t r;

        GAME_VAR(uint16_t, Ask_RunStep) = (uint16_t)((cnt << 8) | 0x80u);
        r = CALL(Player_Draw, side, 3u);
        return (r & 0xffff0000u) | 0x7fu;
    }

    return ((uint32_t)low - 0x80u) & 0xffff0000u;
}
