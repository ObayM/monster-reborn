#include "../decomp.h"

/* returns the largest value local_8 reported by sub_5addc0 over slots (0..4) other than `skip` that are active and pass the Card_CanActivate check; -1 if none */
GAME_FN(0x5ade40, CDECLCALL, int32_t, sub_5ade40, (uint32_t side, int32_t skip)) {
    uint32_t buf[3];
    int32_t best = -1;
    int32_t i = 0;
    uint32_t off = 0;
    do {
        if (i != skip) {
            uint32_t v = GAME_VAR(uint32_t, Place_Card + (side & 1) * 0xd44 + off);
            if ((v & 0xfff) != 0) {
                if (CALL(Card_CanActivate, side, i, 1) != 0) {
                    CALL(sub_5addc0, side, i, buf);
                    if ((int32_t)buf[1] > best) {
                        best = (int32_t)buf[1];
                    }
                }
            }
        }
        off += 0x90;
        i++;
    } while ((int32_t)off <= 0x240);
    return best;
}
