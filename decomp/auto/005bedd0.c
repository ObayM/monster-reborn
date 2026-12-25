#include "../decomp.h"

GAME_FN(0x5bedd0, CDECLCALL, uint32_t, Trunk_HasOlderCards, (void)) {
    uint32_t i = 1;
    uint32_t p = ADDR(Trunk_CardFlags);
    do {
        if (GAME_VAR(uint8_t, p) != 0) {
            uint32_t a = CALL(CardPack_GetEntry, i);
            uint32_t b = CALL(CardPack_GetMaskUpTo);
            if (((a & b) & 0xffff) != 0) {
                uint32_t c = CALL(CardPack_GetEntry, i);
                uint32_t d = CALL(CardPack_GetMask);
                if (((c & d) & 0xffff) == 0) {
                    return 1;
                }
            }
        }
        p += 2;
        i++;
    } while ((int32_t)p < ADDR(Trunk_CardFlagsEnd));
    return 0;
}
