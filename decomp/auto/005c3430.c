#include "../decomp.h"

/* dispatches exception flags and invokes a saved frame continuation */
GAME_FN(0x5c3430, CDECLCALL, uint32_t, sub_5c3430,
        (uint32_t param1, uint32_t param2, uint32_t param3)) {
    if ((*(uint32_t *)(param1 + 4) & 0x66) != 0) {
        *(uint32_t *)(param2 + 0x24) = 1;
        return 1;
    }

    CALL_CDECL(0x5c64e4,
               param1,
               *(uint32_t *)(param2 + 0x0c),
               param3,
               0,
               *(uint32_t *)(param2 + 0x08),
               *(uint32_t *)(param2 + 0x10),
               *(uint32_t *)(param2 + 0x14),
               1);

    if (*(uint32_t *)(param2 + 0x24) == 0) {
        CALL_STD(0x5c327c, param2, param1);
    }

    return CALL_CDECL(*(uint32_t *)(param2 + 0x18));
}
