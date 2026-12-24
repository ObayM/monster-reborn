#include "../decomp.h"

/* one-time initialization guard; invokes a virtual method when armed */
GAME_FN(0x4966f0, CDECLCALL, void, sub_4966f0, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, 0x5f3520);

    if ((flags & 1) == 0) {
        uint8_t new_flags = flags | 1;
        uint8_t enabled = GAME_VAR(uint8_t, 0x5f3528);

        GAME_VAR(uint8_t, 0x5f3520) = new_flags;

        if (enabled != 0) {
            uint32_t obj = GAME_VAR(uint32_t, 0x5f352c);
            if (obj != 0) {
                uint32_t vtable = *(uint32_t *)(obj + 4);
                CALL_THIS(*(uint32_t *)(vtable + 0x20), (void *)(obj + 4), 1);
            }
        }
    }
}
