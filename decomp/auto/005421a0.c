#include "../decomp.h"

/* compares param's string (or a default) against a key; 0xffffffff if no context, else 1 when result < 0 */
GAME_FN(0x5421a0, THISCALL, uint32_t, GameFile_WriteString, (uint32_t self, uint32_t param)) {
    uint32_t ctx = FIELD(uint32_t, self, 0x4);
    uint32_t str;
    int32_t r;

    if (ctx == 0) {
        return 0xffffffff;
    }
    str = FIELD(uint32_t, param, 0x4);
    if (str == 0) {
        str = ADDR(String_Empty);
    }
    r = (int32_t)CALL(Output_Printf, ctx, (uint32_t)STR(0x5eca4c, "%s"), str);
    return (uint32_t)(r < 0);
}
