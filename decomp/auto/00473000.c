#include "../decomp.h"

/* joins "Mege/y/" with the card name, hands the text to the scroll bar's picture list,
 * then measures its arrow and knob pictures */
GAME_FN(0x473000, THISCALL, void, ListScrollBar_Load, (uint8_t *self, uint32_t unused_1, char *name, uint32_t unused_2, uint32_t unused_3)) {
    uint32_t scratch[16]; /* mirrors the original stack area S+0x10 .. S+0x4f */
    uint32_t joined[4];
    uint8_t *pictures = self + 0x64;
    uint32_t *text = &scratch[10];   /* S+0x38 */
    uint32_t *prefix = &scratch[6];  /* S+0x28 */
    uint32_t made_text, made_prefix, vtbl, slot;
    uint32_t source = name ? (uint32_t)(uintptr_t)name : ADDR(String_Empty);

    made_text = CALL(String_Construct, text, source, (uint32_t)(uintptr_t)((uint8_t *)scratch + 2));
    made_prefix = CALL(String_Construct, prefix, STR(0x5eb5e0, "Mege/y/"), (uint32_t)(uintptr_t)((uint8_t *)scratch + 3));
    CALL(String_Concat, joined, made_prefix, made_text);

    vtbl = FIELD(uint32_t, pictures, 0);
    CALL_THIS(FIELD(uint32_t, vtbl, 0), pictures, joined[0], joined[1], joined[2], joined[3]);

    CALL(String_Tidy, prefix, 1);
    CALL(String_Tidy, text, 1);

    /* slot 0: the arrow picture */
    {
        uint8_t *list = (uint8_t *)(uintptr_t)FIELD(uint32_t, pictures, 0x50);
        scratch[1] = 0;
        vtbl = FIELD(uint32_t, list, 0);
        CALL_THIS(FIELD(uint32_t, vtbl, 0), list, (uint32_t)(uintptr_t)&scratch[1]);
    }
    vtbl = FIELD(uint32_t, pictures, 0);
    CALL_THIS(FIELD(uint32_t, vtbl, 8), pictures, scratch[1], 0xffffffff);
    ((uint32_t *)(uintptr_t)FIELD(uint32_t, pictures, 0x28))[scratch[1]] = 0;
    slot = scratch[1];
    {
        uint8_t *surface = (uint8_t *)(uintptr_t)((uint32_t *)(uintptr_t)FIELD(uint32_t, pictures, 0x60))[slot * 2 + 1];
        vtbl = FIELD(uint32_t, surface, 0);
        CALL_THIS(FIELD(uint32_t, vtbl, 0x38), surface, (uint32_t)(uintptr_t)&scratch[4], (uint32_t)(uintptr_t)&scratch[3]);
    }

    /* slot 2: the knob picture */
    {
        uint8_t *list = (uint8_t *)(uintptr_t)FIELD(uint32_t, pictures, 0x50);
        scratch[1] = 2;
        vtbl = FIELD(uint32_t, list, 0);
        CALL_THIS(FIELD(uint32_t, vtbl, 0), list, (uint32_t)(uintptr_t)&scratch[1]);
    }
    vtbl = FIELD(uint32_t, pictures, 0);
    CALL_THIS(FIELD(uint32_t, vtbl, 8), pictures, scratch[1], 0xffffffff);
    ((uint32_t *)(uintptr_t)FIELD(uint32_t, pictures, 0x28))[scratch[1]] = 0;
    slot = scratch[1];
    {
        uint8_t *surface = (uint8_t *)(uintptr_t)((uint32_t *)(uintptr_t)FIELD(uint32_t, pictures, 0x60))[slot * 2 + 1];
        vtbl = FIELD(uint32_t, surface, 0);
        CALL_THIS(FIELD(uint32_t, vtbl, 0x38), surface, (uint32_t)(uintptr_t)&scratch[5], (uint32_t)(uintptr_t)&scratch[2]);
    }

    vtbl = FIELD(uint32_t, self, 0);
    FIELD(uint32_t, self, 0x40) = scratch[2];
    FIELD(uint32_t, self, 0x44) = scratch[2];
    FIELD(uint32_t, self, 0x48) = scratch[3];
    FIELD(uint32_t, self, 0x4c) = 0x4f;
    FIELD(uint32_t, self, 0x60) = 6;
    FIELD(uint8_t, self, 0x50) = 0;
    CALL_THIS(FIELD(uint32_t, vtbl, 0xc), self, 0, 0);

    if (name) {
        uint8_t users = FIELD(uint8_t, name, -1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, (uint32_t)(uintptr_t)(name - 1));
        } else {
            FIELD(uint8_t, name, -1) = (uint8_t)(users - 1);
        }
    }
}
