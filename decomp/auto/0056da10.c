#include "../decomp.h"

/* find index of a card slot (type 3 or 11..13) whose card id matches param_3, else -1 */
GAME_FN(0x56da10, CDECLCALL, int32_t, Field_FindSlotByCardId_56da10, (uint32_t side, int32_t idx, int32_t id)) {
    uint32_t p = side & 1;
    uint32_t off = (uint32_t)idx * 0x90 + p * 0xd44;
    int32_t i = 0;
    if (GAME_VAR(uint16_t, 0xa55d7e + off) == 0)
        return -1;
    uint32_t esi = 0xa55dc0 + off;
    do {
        uint32_t t = GAME_VAR(uint8_t, esi) & 0xf;
        uint16_t cx = GAME_VAR(uint16_t, esi - 0x40);
        if (t == 3 || ((int32_t)t > 10 && (int32_t)t <= 13)) {
            uint32_t r = CALL_CDECL(0x4022e0, (uint32_t)cx);
            if ((uint16_t)r == (uint16_t)id)
                return i;
        }
        i++;
        esi += 2;
    } while (i < (int32_t)GAME_VAR(uint16_t, 0xa55d7e + off));
    return -1;
}
