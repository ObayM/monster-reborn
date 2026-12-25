#include "../decomp.h"

/* looks up an entry matching param_2 in the table selected by param_1 & 1 */
GAME_FN(0x56cd20, CDECLCALL, uint32_t, Table_Lookup_56cd20, (uint32_t param_1, const uint32_t *param_2)) {
    uint32_t sel = param_1 & 1;
    uint8_t *counts = (uint8_t *)&GAME_VAR(uint8_t, Player_BanishedCount) + sel * 0xd44;
    uint32_t *entries = (uint32_t *)((uint8_t *)&GAME_VAR(uint32_t, Player_Banished) + sel * 0xd44);
    uint8_t count = *counts;
    uint32_t i = 0;

    if (count != 0) {
        do {
            uint32_t v = CALL(Duel_GetVersion);
            int match;
            if ((int32_t)v > 0x3e8) {
                match = (*param_2 == entries[i]);
            } else {
                match = (((entries[i] ^ *param_2) & 0xfff) == 0);
            }
            if (match) {
                return CALL(Array_RemoveAt, param_1, i);
            }
            i++;
        } while ((int32_t)i < (int32_t)count);
    }
    return 0;
}
