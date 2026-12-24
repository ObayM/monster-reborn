#include "../decomp.h"

/* initializes an object; the base constructor may overwrite an aliased stack argument slot */
GAME_FN(0x453a10, THISCALL, void *, sub_453a10_453a10, (void *self, uint32_t a, uint32_t b, uint32_t c)) {
    CALL_THIS(0x45cf80, self, 2);

    volatile uint8_t *frame = (volatile uint8_t *)guest_frame();
    uint32_t v14 = *(volatile uint32_t *)(frame + 0x0c);
    uint32_t v1c = *(volatile uint32_t *)(frame + 0x08);

    FIELD(uint32_t, self, 0x14) = v14;

    uint32_t v0c = *(volatile uint32_t *)(frame + 0x10);
    FIELD(uint32_t, self, 0x18) = v0c;
    FIELD(uint32_t, self, 0x0c) = v0c;
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint32_t, self, 0x1c) = v1c;
    FIELD(uint32_t, self, 0x00) = 0x5db3a4;

    return self;
}
