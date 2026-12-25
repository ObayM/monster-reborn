#include "../decomp.h"

/* Sets up/updates the sub-object at this+0x64 (creating it if absent) and positions it from a grid cell */
GAME_FN(0x466920, THISCALL, uint32_t, DeckTable_PickUpTrunkCard, (uint8_t *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)) {
    uint8_t *obj;
    uint8_t *p;
    uint32_t arg;
    uint32_t r;
    int32_t v1, v2;
    uint32_t x, y;

    if (FIELD(uint32_t, self, 0x64) == 0) {
        uint8_t *esi = (uint8_t *)CALL(Mem_Alloc, 0x90);
        uint8_t *ebp;
        /* original also spills the allocation result into the frame slot at esp+0x18 */
        FIELD(uint32_t, (uint8_t *)guest_frame(), 0x18) = (uint32_t)esi;
        if (esi != NULL) {
            uint16_t cx, dx;
            CALL(ScreenObject_Construct, esi, 1);
            CALL(CardSprite_Construct, esi + 0x10, 0xffffffff);
            cx = FIELD(uint16_t, esi, 0x6e);
            dx = FIELD(uint16_t, esi, 0x6c);
            FIELD(uint32_t, esi, 0x64) = 0;
            FIELD(uint32_t, esi, 0x68) = 0;
            FIELD(uint32_t, esi, 0x5c) = 0;
            cx = (uint16_t)((cx & 0x3fc0) | 0x8014);
            dx = (uint16_t)((dx & 0x3ffe) | 0x8000);
            FIELD(uint8_t, esi, 0x1c) = 0;
            FIELD(uint32_t, esi, 0) = ADDR(CardTile_Vtable);
            FIELD(uint32_t, esi, 0x54) = 0;
            FIELD(uint32_t, esi, 0x58) = 0;
            FIELD(uint32_t, esi, 0x60) = 0;
            FIELD(uint32_t, esi, 0x78) = 0x10000;
            FIELD(uint32_t, esi, 0x7c) = 0;
            FIELD(uint32_t, esi, 0x80) = 0;
            FIELD(uint8_t, esi, 0x84) = 0;
            FIELD(uint32_t, esi, 0x70) = 0xffffffff;
            FIELD(uint16_t, esi, 0x6e) = cx;
            FIELD(uint16_t, esi, 0x6c) = dx;
            FIELD(uint32_t, esi, 0xc) = 0x7d3;
            DeckTable_ShowPointed = 1;
            FIELD(uint32_t, esi, 0x74) = 0x100;
            FIELD(uint8_t, esi, 0x1d) = 0;
            FIELD(uint32_t, esi, 0x4c) = 0;
            FIELD(uint8_t, esi, 0x1e) = 0;
            FIELD(uint32_t, esi, 0x20) = 0;
            FIELD(uint32_t, esi, 0x44) = 0;
            FIELD(uint32_t, esi, 0x48) = 0;
            DeckTable_SelectedTile = 0;
            FIELD(uint32_t, esi, 0x50) = a2;
            FIELD(uint32_t, esi, 0x14) = a2;
            ebp = esi;
        } else {
            ebp = NULL;
        }
        p = self + 0x60;
        CALL_THIS(((uint32_t *)FIELD(uint32_t, self, 0x60))[1], p);
        if (ebp != NULL) {
            FIELD(uint8_t *, p, 4) = ebp;
            FIELD(uint8_t *, p, 0xc) = p;
            FIELD(uint8_t *, p, 8) = p;
        }
    } else {
        obj = FIELD(uint8_t *, self, 0x64);
        FIELD(uint32_t, obj, 0x50) = a2;
        FIELD(uint32_t, obj, 0x14) = a2;
    }

    obj = FIELD(uint8_t *, self, 0x64);
    FIELD(uint8_t, obj, 0x1e) = (uint8_t)a4;

    obj = FIELD(uint8_t *, self, 0x64);
    if (FIELD(int32_t, obj, 0x74) > 0x7f)
        arg = FIELD(uint32_t, obj, 0x14);
    else
        arg = 0;

    r = CALL(ImageList_Get, (uint32_t)CardArt_MiniList, arg);
    CALL_THIS(((uint32_t *)FIELD(uint32_t, r, 0))[0x38 / 4], r,
              (uint32_t)((uint8_t *)guest_frame() + 0x14),
              (uint32_t)((uint8_t *)guest_frame() + 0x10));

    obj = FIELD(uint8_t *, self, 0x64);
    FIELD(uint32_t, obj, 0x18) = a1;
    obj = FIELD(uint8_t *, self, 0x64);
    FIELD(uint32_t, obj, 0x4c) = 1;

    v1 = ORIG_STACK(int32_t, 0x14);
    v2 = ORIG_STACK(int32_t, 0x10);

    y = (uint32_t)a3 * 55u + GAME_VAR(uint32_t, 0x5db694) + (uint32_t)(v2 / 2);
    x = (uint32_t)(v1 / 2) + GAME_VAR(uint32_t, 0x5db690);

    obj = FIELD(uint8_t *, self, 0x64);
    FIELD(uint32_t, obj, 0x20) = 0;
    FIELD(uint8_t, obj, 0x84) = 1;
    FIELD(uint32_t, obj, 0x5c) = x;
    FIELD(uint32_t, obj, 0x54) = x;
    FIELD(uint32_t, obj, 0x64) = x;
    FIELD(uint32_t, obj, 0x60) = y;
    FIELD(uint32_t, obj, 0x58) = y;
    FIELD(uint32_t, obj, 0x68) = y;
    FIELD(uint32_t, obj, 0x80) = 0x100;
    return x;
}
