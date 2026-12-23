#include "../decomp.h"

/* checks card/object flags and card IDs to decide whether it should be skipped */
GAME_FN(0x5bbda0, CDECLCALL, uint32_t, sub_5bbda0, (uint8_t *param_1)) {
    uint32_t value;

    value = (uint32_t)*(volatile uint16_t *)(param_1 + 2);
    if ((value & 0x3000) != 0x2000) {
        if ((*(volatile uint8_t *)(param_1 + 4) & 8) != 0) {
            return 1;
        }

        value = CALL_CDECL(0x4025d0, (uint32_t)*(volatile uint16_t *)(param_1 + 0));
        if ((uint16_t)value < 0x15) {
            return 0;
        }

        value = CALL_CDECL(0x402700, (uint32_t)*(volatile uint16_t *)(param_1 + 0));
        value &= 0xffff;
        if ((int32_t)value >= 2 && (int32_t)value <= 4) {
            return 0;
        }

        value = CALL_CDECL(0x4022e0, (uint32_t)*(volatile uint16_t *)(param_1 + 0));
        value &= 0xffff;
        if ((int32_t)value <= 0x28a) {
            if (value == 0x28a || value == 0x47 || value == 0x15b) {
                return 0;
            }
        } else {
            if (value == 0x291 || value == 0x4ce) {
                return 0;
            }
        }
        return 1;
    }

    return 0;
}
