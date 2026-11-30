#include "../decomp.h"

/* writes two fields (at 0x14 and 0x18) to out params, or zeros if field 0x08 is null */
GAME_FN(0x4977d0, THISCALL, void, sub_4977d0_4977d0, (void *self, uint32_t *out_a, uint32_t *out_b)) {
    if (FIELD(uint32_t, self, 0x8) == 0) {
        *out_b = 0;
        *out_a = 0;
        return;
    }
    *out_a = FIELD(uint32_t, self, 0x14);
    *out_b = FIELD(uint32_t, self, 0x18);
}
