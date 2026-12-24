#include "../decomp.h"

/* sets state fields; when mode == 3, updates three entries via the sub-object's vtable and fires an event */
GAME_FN(0x480b40, THISCALL, void, sub_480b40, (uint8_t *self, uint32_t a, int32_t mode)) {
    FIELD(uint32_t, self, 0x9c) = a;
    FIELD(int32_t, self, 0xa0) = mode;
    FIELD(uint32_t, self, 0xa4) = 0;
    if (mode == 3) {
        volatile uint32_t stack_pad[2];
        stack_pad[0] = 0;
        stack_pad[1] = 0;

        int32_t i = 1;
        uint8_t *obj = self + 0x10;
        do {
            uint8_t b = (uint8_t)~GAME_VAR(uint8_t, 0xa54e5c);
            uint32_t m = b & 1;
            uint32_t eq = (a == m) ? 1u : 0u;
            uint32_t fn = ((uint32_t *)FIELD(uint32_t, obj, 0))[2];
            CALL_THIS(fn, obj, (uint32_t)(eq * 7 + i + 0xc), 0xffffffffu);
            i += 2;
        } while (i < 7);

        (void)stack_pad[0];
        CALL_CDECL(0x5c03d0, 0x10000011, 0);
    }
}
