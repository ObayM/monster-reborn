#include "../decomp.h"

/* handles a small set of window/state notifications for a dialog-like helper */
GAME_FN(0x567160, THISCALL, uint32_t, sub_567160,
        (uint8_t *self, uint32_t hwndArg, uint32_t sel, uint32_t val, uint32_t unused4)) {
    if (sel == 2) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da308), FIELD(uint32_t, self, 0x08), 0);
        CALL_STD(GAME_VAR(uint32_t, 0x5da2e8), FIELD(uint32_t, self, 0x08), 0xfffffff0u, 0x80000000u);
        CALL_STD(GAME_VAR(uint32_t, 0x5da2f0), hwndArg, 0xfffffffeu, 0, 0, 0, 0, 3);
        return 0;
    }
    if (sel == 5) {
        if (val == 0) {
            FIELD(uint8_t, self, 0x6c) = 0;
            return 0;
        }
        if (val == 1) {
            FIELD(uint8_t, self, 0x6c) = 1;
            return 0;
        }
        return 0;
    }
    if (sel == 0x1c) {
        if (val != 0) {
            FIELD(uint8_t, self, 0x6c) = 0;
        }
        return 0;
    }
    if (sel == 0x82) {
        FIELD(uint32_t, self, 0x08) = 0;
    }
    return 0;
}
