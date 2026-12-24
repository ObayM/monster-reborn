#include "../decomp.h"

/* Finds the index of a key in a NULL-terminated global string array, matching case-insensitively up to keyLen. */
GAME_FN(0x5cfc4a, CDECLCALL, int32_t, StrList_FindKey_5cfc4a, (const uint8_t *key, uint32_t keyLen)) {
    uint32_t *entry = (uint32_t *)GAME_VAR(uint32_t, 0xa539b0);
    const uint8_t *str = (const uint8_t *)*entry;

    while (str != 0) {
        if (CALL_CDECL(0x5cf3ad, key, str, keyLen) == 0) {
            uint8_t c = str[keyLen];
            if (c == '=' || c == '\0') {
                int32_t delta = (int32_t)((uint32_t)entry - GAME_VAR(uint32_t, 0xa539b0));
                return delta >> 2;
            }
        }
        str = (const uint8_t *)entry[1];
        entry++;
    }

    {
        int32_t delta = (int32_t)((uint32_t)entry - GAME_VAR(uint32_t, 0xa539b0));
        return -(delta >> 2);
    }
}
