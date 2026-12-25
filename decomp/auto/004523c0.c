#include "../decomp.h"

/* releases a refcounted string in +0xb8, resets fields and subobjects, then drops a global refcount */
GAME_FN(0x4523c0, THISCALL, uint32_t, FusionEffect_Destruct, (void *self)) {
    uint8_t *block = (uint8_t *)FIELD(uint32_t, self, 0xb8);
    if (block != 0) {
        uint8_t ref = block[-1];
        if (ref == 0 || ref == 0xff) {
            CALL(Mem_Free, block - 1);
        } else {
            block[-1] = (uint8_t)(ref - 1);
        }
    }

    FIELD(uint32_t, self, 0xb8) = 0;
    FIELD(uint32_t, self, 0xbc) = 0;
    FIELD(uint32_t, self, 0xc0) = 0;

    uint8_t *esi = (uint8_t *)self + 0x38;
    FIELD(uint32_t, esi, 0x00) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), esi, 0x7fffffff);

    uint32_t last = FIELD(uint32_t, esi, 0x64);
    uint32_t first = FIELD(uint32_t, esi, 0x60);
    uint8_t *edi = esi + 0x5c;
    CALL(OwnVec_Erase, edi, first, last);
    CALL(OwnVec_Clear, edi);
    CALL(AssetList_Destruct, esi);

    FIELD(uint32_t, self, 0x34) = ADDR(CardArt_Vtable);

    uint32_t count = CardArt_Users - 1;
    CardArt_Users = count;
    if (count == 0) {
        uint8_t *obj = (uint8_t *)(uint32_t)CardArt_FullList;
        if (obj != 0) {
            uint32_t *vtable = *(uint32_t **)obj;
            CALL_THIS(vtable[0x0d], obj, 1);
            CardArt_FullList = (Layout *)(0);
        }
        obj = (uint8_t *)(uint32_t)CardArt_MiniList;
        if (obj != 0) {
            uint32_t *vtable = *(uint32_t **)obj;
            CALL_THIS(vtable[0x0d], obj, 1);
            CardArt_MiniList = (Layout *)(0);
        }
    }

    return CALL(ScreenObject_Destruct, self);
}
