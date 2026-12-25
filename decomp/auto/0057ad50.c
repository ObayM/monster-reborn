#include "../decomp.h"

/* Looks up a flag word by command byte and channel, returning its low bit unless bit 1 is set */
GAME_FN(0x57ad50, CDECLCALL, uint32_t, sub_57ad50, (uint32_t unused, uint32_t param_2)) {
    uint32_t idx = (param_2 >> 8) & 0xff;
    uint32_t channel = param_2 & 1;
    uint16_t flags;

    if ((int32_t)idx >= 5) {
        return 0;
    }

    flags = *(uint16_t *)(Place_Flags + idx * 0x90 + channel * 0xd44);
    if (flags & 2) {
        return 0;
    }
    return flags & 1;
}
