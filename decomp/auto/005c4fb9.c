#include "../decomp.h"

/* what `throw` calls. The template at 5ddd50 holds the exception's number, its flags and the count of values */
GAME_FN(0x5c4fb9, STDCALL, uint32_t, CxxThrowException_5c4fb9, (uint32_t object, uint32_t type)) {
    const uint32_t *record = (const uint32_t *)0x5ddd50;
    uint32_t values[3] = { record[5], object, type };
    return CALL_STD(GAME_VAR(uint32_t, 0x5da16c), record[0], record[1], record[4], values);
}
