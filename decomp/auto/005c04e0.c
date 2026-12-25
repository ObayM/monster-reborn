#include "../decomp.h"

/* validates a tagged handle and forwards it to the lookup routine when the subsystem is active */
GAME_FN(0x5c04e0, CDECLCALL, uint32_t, sub_5c04e0, (uint32_t param)) {
    if (GAME_VAR(uint8_t, 0xa53878) == 0) {
        return 0xffffffffu;
    }
    if ((param & 0xf0000000u) != 0x10000000u) {
        return 0xffffffffu;
    }
    return CALL(Handle_GetEntry, &param);
}
