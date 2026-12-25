#include "../decomp.h"

/* Tears down sub-object members: destroys arrays, releases refcounted buffer, frees vectors. */
GAME_FN(0x4625c0, THISCALL, uint32_t, SortPanel_Destruct, (uint8_t *self))
{
    CALL(Array_DestructEach, (uint32_t)(uintptr_t)(self + 0xf0), 0xc8, 7, AT_Button_Destruct);

    uint8_t *it = (uint8_t *)(uintptr_t)*(uint32_t *)(self + 0xe0);
    uint8_t *end = (uint8_t *)(uintptr_t)*(uint32_t *)(self + 0xe4);
    while (it != end) {
        uint32_t *vtbl = *(uint32_t **)it;
        CALL_THIS(vtbl[0], it, 0);
        it += 0x10;
    }

    CALL(Mem_Free, *(uint32_t *)(self + 0xe0));
    *(uint32_t *)(self + 0xe0) = 0;
    *(uint32_t *)(self + 0xe4) = 0;
    *(uint32_t *)(self + 0xe8) = 0;

    uint8_t *sub = self + 0x10;

    uint32_t buf = *(uint32_t *)(sub + 0x80);
    if (buf != 0) {
        uint8_t c = *(uint8_t *)(uintptr_t)(buf - 1);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, buf - 1);
        } else {
            *(uint8_t *)(uintptr_t)(buf - 1) = (uint8_t)(c - 1);
        }
    }
    *(uint32_t *)(sub + 0x80) = 0;
    *(uint32_t *)(sub + 0x84) = 0;
    *(uint32_t *)(sub + 0x88) = 0;

    *(uint32_t *)(sub + 0x00) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), sub, 0x7fffffff);

    uint32_t *vec = (uint32_t *)(sub + 0x5c);
    uint32_t res = CALL(Vector8_MoveObjects, vec[2], vec[2], vec[1]);
    uint32_t oldend = vec[2];
    CALL(OwnVec_DestroyRange, res, oldend);
    vec[2] = res;

    uint32_t cur = vec[1];
    while (cur != res) {
        CALL(OwnedPtr_Delete, (uint8_t *)(uintptr_t)cur, 0);
        cur += 8;
    }

    CALL(Mem_Free, vec[1]);
    vec[1] = 0;
    vec[2] = 0;
    vec[3] = 0;

    CALL(AssetList_Destruct, sub);
    return CALL(ScreenObject_Destruct, self);
}
