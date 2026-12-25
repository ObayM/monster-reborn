#include "../decomp.h"

/* counts entries in one of two card-id tables whose id matches the low 16 bits of param_2 */
GAME_FN(0x569300, CDECLCALL, uint32_t, sub_569300, (uint32_t param_1, uint32_t param_2)) {
    uint32_t a = param_1 & 0x1;
    uint32_t off = a * 0xd44;
    uint16_t hdr = *(uint16_t *)(Player_HandCount + off);
    uint32_t count = 0;
    if ((hdr & 0xff00) != 0) {
        uint32_t ebx = Player_Deck + off;
        uint32_t i = 0;
        do {
            uint32_t idx = (*(uint16_t *)ebx) & 0xfff;
            uint32_t r = CALL(Card_Kind, idx);
            if ((uint16_t)r == (uint16_t)param_2) {
                count++;
            }
            i++;
            ebx += 4;
            uint32_t limit = (uint32_t)(*(uint16_t *)(Player_HandCount + off)) >> 8;
            if ((int32_t)i >= (int32_t)limit) break;
        } while (1);
    }
    return count;
}
