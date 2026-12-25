#include "../decomp.h"

/* the SoftCursor object: OverHook base first, the cursor's own fields from 0x10 on */
typedef struct SoftCursorFields {
    uint32_t vtable;            /* 0x00 */
    uint32_t unknown_04;        /* 0x04 */
    uint32_t unknown_08;        /* 0x08 */
    uint32_t unknown_0c;        /* 0x0c */
    uint8_t unknown_10;         /* 0x10 */
    uint8_t unknown_11;         /* 0x11 */
    uint8_t unknown_12[2];      /* 0x12 */
    uint32_t layer_vtable;      /* 0x14 */
    uint32_t unknown_18;        /* 0x18 */
    uint32_t unknown_1c;        /* 0x1c */
    uint32_t unknown_20;        /* 0x20 */
    uint32_t hwnd;              /* 0x24  the current window's handle */
    uint32_t unknown_28;        /* 0x28 */
    uint32_t unknown_2c;        /* 0x2c */
    uint32_t unknown_30;        /* 0x30 */
    uint32_t unknown_34;        /* 0x34 */
    uint32_t unknown_38;        /* 0x38 */
    uint32_t unknown_3c;        /* 0x3c */
} SoftCursorFields;

/* constructor: base initialisation, then the soft cursor's own fields */
GAME_FN(0x54b480, THISCALL, uint32_t *, SoftCursor_Construct, (uint32_t *self)) {
    SoftCursorFields *cursor = (SoftCursorFields *)self;
    CALL(OverHook_Construct, self);
    cursor->layer_vtable = ADDR(LayerRef_Vtable);
    cursor->unknown_18 = 0;
    cursor->unknown_20 = 0;
    cursor->unknown_1c = 0;
    cursor->vtable = ADDR(SoftCursor_Vtable);
    cursor->unknown_10 = 0;
    cursor->unknown_11 = 1;
    cursor->unknown_04 = 0;
    cursor->unknown_08 = 0;
    cursor->hwnd = CALL(WinApp_GetCurrentWindow);
    cursor->unknown_28 = 0;
    cursor->unknown_2c = 0;
    cursor->unknown_30 = 0;
    cursor->unknown_34 = 0;
    cursor->unknown_3c = 0;
    cursor->unknown_38 = 0;
    return self;
}
