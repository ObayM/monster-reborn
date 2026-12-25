#include "../decomp.h"

/* only the face-up ones, only the ones in attack position */
GAME_FN(0x569d90, CDECLCALL, uint32_t, Field_CountMonstersIf, (uint32_t player, int32_t reqBit1, int32_t noBit0)) {
    uint32_t count = 0;
    uint8_t *p = (uint8_t *)(ADDR(Place_Flags) + (player & 1) * 0xd44);
    int i;
    for (i = 5; i != 0; i--) {
        if ((*(uint32_t *)(p - 6) & 0xfff) != 0) {
            int a = 0, b = 0;
            if (reqBit1 == 0 || (*p & 2) != 0) a = 1;
            if (noBit0 == 0 || (*p & 1) == 0) b = 1;
            if (a && b) count++;
        }
        p += 0x90;
    }
    return count & 0xffff;
}
