#include "../decomp.h"

/* nudges [this+0x10] up or down within [0, this+0x18] based on flag queries, then applies it */
GAME_FN(0x48dfb0, THISCALL, void, TutorialMenu_HandleKeys, (uint8_t *self)) {
    uint32_t f;
    int32_t ebx;
    int32_t edi;

    f = (uint8_t)CALL(Keys_IsPressed, (uint8_t *)(FIELD(uint32_t, self, 0x0c) + 0x410), 1);
    if (f != 0) goto update;
    f = (uint8_t)CALL(Keys_IsPressed, (uint8_t *)(FIELD(uint32_t, self, 0x0c) + 0x410), 2);
    if (f != 0) goto update;
    f = (uint8_t)CALL(Keys_IsPressed, (uint8_t *)(FIELD(uint32_t, self, 0x0c) + 0x410), 4);
    if (f != 0) goto update;
    f = (uint8_t)CALL(Keys_IsPressed, (uint8_t *)(FIELD(uint32_t, self, 0x0c) + 0x410), 3);
    if (f != 0) goto update;
    if (FIELD(int32_t, self, 0x10) >= 0) return;
    f = (uint8_t)CALL(Keys_IsPressed, (uint8_t *)(FIELD(uint32_t, self, 0x0c) + 0x410), 6);
    if (f == 0) return;

update:
    ebx = FIELD(int32_t, self, 0x18) + 1;
    edi = FIELD(int32_t, self, 0x10);
    f = (uint8_t)CALL(Keys_IsPressed, (uint8_t *)(FIELD(uint32_t, self, 0x0c) + 0x410), 1);
    if (f != 0) goto dec_step;
    f = (uint8_t)CALL(Keys_IsPressed, (uint8_t *)(FIELD(uint32_t, self, 0x0c) + 0x410), 3);
    if (f != 0) goto dec_step;
    f = (uint8_t)CALL(Keys_IsPressed, (uint8_t *)(FIELD(uint32_t, self, 0x0c) + 0x410), 2);
    if (f != 0) goto inc_step;
    f = (uint8_t)CALL(Keys_IsPressed, (uint8_t *)(FIELD(uint32_t, self, 0x0c) + 0x410), 4);
    if (f == 0) goto clamp;

inc_step:
    ebx = ebx - 1;
    edi = edi + ((edi < ebx) ? 1 : 0);
    goto clamp;

dec_step:
    edi = edi - ((edi > 0) ? 1 : 0);

clamp:
    if (edi < 0) edi = 0;
    CALL(TutorialMenu_MoveCursorToItem, self, edi);
}
