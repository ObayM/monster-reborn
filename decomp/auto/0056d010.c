#include "../decomp.h"

/* removes the first entry in per-set list matching a key (low-12-bit compare when counter <= 1000), shifting later entries down */
GAME_FN(0x56d010, CDECLCALL, uint32_t, EntryList_RemoveMatch, (uint32_t param_1, uint32_t *param_2)) {
    uint32_t sel = param_1 & 1;
    uint32_t stride = sel * 0xd44;
    uint8_t *countp = (uint8_t *)&GAME_VAR(uint8_t, Player_HandCount) + stride;
    uint32_t *entries = (uint32_t *)((uint8_t *)&GAME_VAR(uint32_t, Player_Hand) + stride);

    if (countp[0] == 0) {
        return 0;
    }

    uint32_t i = 0;
    do {
        uint32_t rv = CALL(sub_44baa0);
        uint32_t match;
        if ((int32_t)rv <= 0x3e8) {
            match = ((entries[i] ^ *param_2) & 0xfff) == 0;
        } else {
            match = entries[i] == *param_2;
        }
        if (match) {
            uint16_t w = FIELD(uint16_t, countp, 0);
            uint16_t nw = (uint16_t)((w & 0xff00) | ((w - 1) & 0xff));
            FIELD(uint16_t, countp, 0) = nw;

            uint32_t j = i;
            while (j < (uint32_t)countp[0]) {
                CALL(CopyWord_5675c0, &entries[j], &entries[j + 1]);
                j++;
            }
            return 1;
        }
        i++;
    } while (i < (uint32_t)countp[0]);
    return 0;
}
