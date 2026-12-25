#include "../decomp.h"

/* checks player slot table entries against a zone/state field, returning 0 on mismatch */
GAME_FN(0x582440, CDECLCALL, uint32_t, sub_582440, (uint8_t *param)) {
    uint32_t side = param[2] & 1;
    if (CALL(CountActiveSlots_569d50, side) == 0) {
        return 0;
    }

    uint32_t i = 0;
    side = param[2] & 1;

    if (*(uint8_t *)(0xa55d68 + side * 0xd44) != 0) {
        do {
            uint32_t entry = *(uint32_t *)(0xa56434 + (i + side * 0x351) * 4);
            uint32_t entry_field = ((entry >> 12) & 1) + (((entry >> 24) & 0x7f) << 1);
            uint32_t param_field = (((uint32_t)*(uint16_t *)(param + 4)) >> 5) & 0xff;

            if (entry_field != param_field) {
                side = param[2] & 1;
                uint32_t slot_ptr = CALL(sub_5700f0, side, 0xb, i);
                uint32_t slot = *(uint32_t *)(uintptr_t)slot_ptr;
                if (((slot >> 12) & 1) != side) {
                    return 0;
                }
            }

            i++;
        } while ((int32_t)i < (int32_t)(uint32_t)*(uint8_t *)(0xa55d68 + side * 0xd44));
    }

    return 1;
}
