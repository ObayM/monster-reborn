#include "../decomp.h"

/* the best attack and defense among the player's monsters; face-down ones too when skipBusy is 0 */
GAME_FN(0x5aff10, CDECLCALL, void, Field_GetBestStats, (uint32_t player, int32_t *outAttack, int32_t *outDefense, int32_t skipBusy)) {
    int32_t stats[3];

    *outDefense = 0;
    *outAttack = 0;
    uint8_t *flags = (uint8_t *)(ADDR(Place_Flags) + (player & 1) * 0xd44);
    for (int32_t place = 0; place < 5; place++, flags += 0x90) {
        if ((FIELD(uint32_t, flags, -6) & 0xfff) != 0) {
            if ((FIELD(uint16_t, flags, 0) & 2) != 0) {
                CALL(Monster_CalcStats, player, place, stats);
            } else {
                if (skipBusy != 0)
                    continue;
                FIELD(uint16_t, flags, 0) = (uint16_t)(FIELD(uint16_t, flags, 0) | 2);
                CALL(Monster_CalcStats, player, place, stats);
                FIELD(uint16_t, flags, 0) = (uint16_t)(FIELD(uint16_t, flags, 0) & 0xfffd);
            }
            int32_t best = *outAttack;
            if (!(best > stats[1]))
                best = stats[1];
            *outAttack = best;
            best = *outDefense;
            if (!(best > stats[2]))
                best = stats[2];
            *outDefense = best;
        }
    }
}
