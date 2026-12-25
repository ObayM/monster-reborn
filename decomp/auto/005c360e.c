#include "../decomp.h"

/* returns the length of a null-terminated 16-bit string */
GAME_FN(0x5c360e, CDECLCALL, uint32_t, WideStr_Len, (const uint16_t *str)) {
    const uint16_t *end = str;
    while (*end) {
        end++;
    }
    return (uint32_t)(end - str);
}
