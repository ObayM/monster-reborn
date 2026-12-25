#include "../decomp.h"

/* moves a 16-byte temporary into this+0x2a8, then releases its refcounted buffer */
GAME_FN(0x471460, THISCALL, void, ListScreen_SetName, (uint8_t *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)) {
    uint32_t *str = STACK_ARGS(uint32_t, 0);   /* the by-value argument, which both calls fill in place */
    CALL(ListScreen_CutToBaseName, str);
    CALL(TextInput_SetText, self + 0x2a8, str);

    uint8_t *p = (uint8_t *)str[1];
    if (p != 0) {
        uint8_t c = p[-1];
        if (c != 0 && c != 0xff) {
            p[-1] = c - 1;
            return;
        }
        CALL(Mem_Free, p - 1);
    }
}
