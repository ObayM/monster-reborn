#include "../decomp.h"

/* constructor: runs base initializers, sets vtables and default fields */
GAME_FN(0x48cae0, THISCALL, void *, TutorialBustUp_Construct, (void *self, uint32_t arg)) {
    uint8_t *p = (uint8_t *)self;

    CALL(ScreenObject_Construct, self, 1);
    CALL(AssetList_Construct, p + 0x28);

    {
        uint8_t b = (uint8_t)arg;

        *(volatile uint8_t  *)(p + 0x84) = b;
        *(volatile uint32_t *)(p + 0x88) = 0;
        *(volatile uint32_t *)(p + 0x8c) = 0;
        *(volatile uint32_t *)(p + 0x90) = 0;
        *(volatile uint8_t  *)(p + 0x94) = 0;
        *(volatile uint32_t *)(p + 0xa0) = 0;
        *(volatile uint32_t *)(p + 0x9c) = 0;
        *(volatile uint32_t *)(p + 0x98) = 0;
        *(volatile uint8_t  *)(p + 0xa4) = b;
        *(volatile uint32_t *)(p + 0xa8) = 0;
        *(volatile uint32_t *)(p + 0xac) = 0;
        *(volatile uint32_t *)(p + 0xb0) = 0;
    }

    *(volatile uint32_t *)(p + 0x28) = ADDR(Layout_Vtable);

    *(volatile uint32_t *)(p + 0x00) = ADDR(TutorialBustUp_Vtable);
    *(volatile uint32_t *)(p + 0x0c) = 0x700;
    *(volatile uint32_t *)(p + 0x14) = 0;
    *(volatile uint32_t *)(p + 0x1c) = 0;
    *(volatile uint32_t *)(p + 0x20) = 0;
    *(volatile uint32_t *)(p + 0x24) = 0;

    CALL(TutorialBustUp_SetSide, self, arg);
    *(volatile uint8_t *)(p + 0x18) = 0;

    return self;
}
