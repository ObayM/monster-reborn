#include "../decomp.h"

/* searches the count-entry table selected by (index & 1) for a value matching key;
   compares only the low 12 bits when the clock returned by 0x44baa0 is <= 1000, else the full word */
GAME_FN(0x56d100, CDECLCALL, int32_t, Table_FindMatch_56d100, (uint32_t index, uint32_t *key)) {
    uint32_t esi = (index & 1) * 0xd44u;
    uint32_t i;
    uint32_t *p;

    if (*(uint8_t *)(0x00a55d68u + esi) == 0)
        return -1;
    p = (uint32_t *)(0x00a56434u + esi);
    for (i = 0; ; i++) {
        uint32_t r = CALL_CDECL(0x44baa0);
        uint32_t match;
        uint32_t count;

        if ((int32_t)r <= 1000) {
            match = (((*p ^ *key) & 0xfffu) == 0);
        } else {
            match = (*p == *key);
        }
        if (match)
            return (int32_t)i;
        count = *(uint8_t *)(0x00a55d68u + esi);
        p++;
        if (!((int32_t)(i + 1) < (int32_t)count))
            return -1;
    }
}
