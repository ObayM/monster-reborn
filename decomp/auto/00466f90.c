#include "../decomp.h"

typedef struct SharedRef SharedRef;
struct SharedRef {
    void **vtbl;        /* 0x00 */
    void *obj;          /* 0x04 */
    SharedRef *next;    /* 0x08 */
    SharedRef *prev;    /* 0x0c */
};
_Static_assert(offsetof(SharedRef, vtbl) == 0 && offsetof(SharedRef, obj) == 4 &&
               offsetof(SharedRef, next) == 8 && offsetof(SharedRef, prev) == 0x0c,
               "SharedRef");

/* allocates and initializes a 0x90-byte game object, then registers it through a temporary shared reference */
GAME_FN(0x466f90, THISCALL, uint32_t, DeckTable_AddFlyingTile,
        (uint8_t *self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5))
{
    uint8_t *obj;
    uint16_t w6e;
    uint16_t w6c;
    SharedRef local;

    obj = (uint8_t *)CALL(Mem_Alloc, 0x90);
    if (obj != 0) {
        CALL(ScreenObject_Construct, obj, 1);
        CALL(CardArt_ConstructBase, obj + 0x10);

        *(volatile uint32_t *)(obj + 0x14) = 0xffffffffu;
        *(volatile uint32_t *)(obj + 0x70) = 0xffffffffu;

        w6e = *(volatile uint16_t *)(obj + 0x6e);
        *(volatile uint32_t *)(obj + 0x64) = 0;
        *(volatile uint32_t *)(obj + 0x5c) = 0;
        w6c = *(volatile uint16_t *)(obj + 0x6c);

        *(volatile uint8_t *)(obj + 0x1c) = 0;
        *(volatile uint32_t *)(obj + 0x00) = ADDR(CardTile_Vtable);
        *(volatile uint32_t *)(obj + 0x54) = 0;
        *(volatile uint32_t *)(obj + 0x58) = 0;
        *(volatile uint32_t *)(obj + 0x68) = 0;
        *(volatile uint32_t *)(obj + 0x60) = 0;
        *(volatile uint32_t *)(obj + 0x78) = 0x10000u;
        *(volatile uint32_t *)(obj + 0x7c) = 0;
        *(volatile uint32_t *)(obj + 0x80) = 0;
        *(volatile uint8_t *)(obj + 0x84) = 0;
        *(volatile uint16_t *)(obj + 0x6e) = (uint16_t)((w6e & 0x3fc0u) | 0x8014u);
        *(volatile uint16_t *)(obj + 0x6c) = (uint16_t)((w6c & 0x3ffeu) | 0x8000u);

        *(volatile uint32_t *)(obj + 0x0c) = 3000;
        DeckTable_ShowPointed = 1;
        *(volatile uint32_t *)(obj + 0x74) = 0x100u;
        *(volatile uint8_t *)(obj + 0x1d) = 0;
        *(volatile uint32_t *)(obj + 0x4c) = 0;
        *(volatile uint8_t *)(obj + 0x1e) = 0;
        *(volatile uint32_t *)(obj + 0x20) = 0;
        *(volatile uint32_t *)(obj + 0x44) = 0;
        *(volatile uint32_t *)(obj + 0x48) = 0;
        DeckTable_SelectedTile = 0;
        *(volatile uint32_t *)(obj + 0x50) = arg1;
        *(volatile uint32_t *)(obj + 0x14) = arg1;
    }

    *(volatile uint32_t *)(obj + 0x64) = arg4;
    *(volatile uint32_t *)(obj + 0x54) = arg2;
    *(volatile uint32_t *)(obj + 0x58) = arg3;
    *(volatile uint32_t *)(obj + 0x20) = 0;
    *(volatile uint8_t *)(obj + 0x84) = 1;
    *(volatile uint32_t *)(obj + 0x68) = arg5;
    *(volatile uint32_t *)(obj + 0x5c) = arg2;
    *(volatile uint32_t *)(obj + 0x60) = arg3;
    *(volatile uint32_t *)(obj + 0x80) = 0;

    local.obj = (void *)0;
    local.vtbl = (void **)ADDR(TileRef_Vtable);
    local.prev = (SharedRef *)0;
    local.next = (SharedRef *)0;

    CALL_THIS(GAME_VAR(uint32_t, 0x5db7fc), &local);

    if (obj != 0) {
        local.obj = obj;
        local.prev = &local;
        local.next = &local;
    }

    CALL(Vector_InsertTileRefs, self, *(uint32_t *)(self + 0x8), 1, &local);

    local.vtbl = (void **)ADDR(TileRef_Vtable);
    return CALL(SharedRef_Release, &local);
}
