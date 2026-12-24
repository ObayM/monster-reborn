#include "../decomp.h"

/* Finds an unused or matching table slot for a card ID. */
GAME_FN(0x5afca0, CDECLCALL, int32_t, sub_5afca0, (uint32_t param_1)) {
    uint32_t id;
    uint32_t g;
    uint32_t i;
    uint32_t *entry;
    int32_t eligible;
    uint32_t r;

    id = CALL_CDECL(0x402460, param_1) & 0xffff;
    eligible = 0;
    g = GAME_VAR(uint32_t, 0xa585a4);

    if ((uint16_t)g != 0) {
        i = 0;
        entry = &GAME_VAR(uint32_t, 0xa582a4);
        for (;;) {
            if (CALL_CDECL(0x5afc10, i) == 0) {
                if ((*entry & 0xfff) != id) {
                    eligible++;
                }
            }
            g = GAME_VAR(uint32_t, 0xa585a4);
            i++;
            entry++;
            if (!((int32_t)i < (int32_t)(g & 0xffff))) break;
        }
        if (eligible != 0) goto select_eligible;
    }

    i = 0;
    if ((uint16_t)g == 0) return -1;
    for (;;) {
        if (CALL_CDECL(0x5afc10, i) == 0) return (int32_t)i;
        g = GAME_VAR(uint32_t, 0xa585a4);
        i++;
        if (!((int32_t)i < (int32_t)(g & 0xffff))) break;
    }
    return -1;

select_eligible:
    r = CALL_CDECL(0x5bddb0, eligible);
    i = 0;
    if ((uint16_t)GAME_VAR(uint32_t, 0xa585a4) == 0) return -1;
    entry = &GAME_VAR(uint32_t, 0xa582a4);
    for (;;) {
        if (CALL_CDECL(0x5afc10, i) == 0 && (*entry & 0xfff) != id) {
            if (r == 0) return (int32_t)i;
            r--;
        }
        g = GAME_VAR(uint32_t, 0xa585a4);
        i++;
        entry++;
        if (!((int32_t)i < (int32_t)(g & 0xffff))) break;
    }
    return -1;
}
