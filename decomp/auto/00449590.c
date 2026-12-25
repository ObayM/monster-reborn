#include "../decomp.h"

/* Destructor-like teardown of a game object, releasing embedded containers and refcounted strings */
GAME_FN(0x449590, THISCALL, uint32_t, FieldView_Destruct, (uint32_t self)) {
    FIELD(uint32_t, self, 0x15c) = ADDR(LayerRef_Vtable);

    {
        uint32_t next = FIELD(uint32_t, self, 0x164);
        if (next != 0) {
            if (next == self + 0x15c) {
                uint32_t obj = FIELD(uint32_t, self, 0x160);
                if (obj != 0) {
                    uint32_t vtbl = FIELD(uint32_t, obj, 0);
                    uint32_t fn = FIELD(uint32_t, vtbl, 0);
                    CALL_THIS(fn, obj, 1);
                }
            } else {
                uint32_t prev = FIELD(uint32_t, self, 0x168);
                FIELD(uint32_t, next, 0xc) = prev;
                uint32_t prev2 = FIELD(uint32_t, self, 0x168);
                uint32_t next2 = FIELD(uint32_t, self, 0x164);
                FIELD(uint32_t, prev2, 0x8) = next2;
            }
            FIELD(uint32_t, self, 0x168) = 0;
            FIELD(uint32_t, self, 0x164) = 0;
        }
    }

    FIELD(uint32_t, self, 0x160) = 0;
    FIELD(uint32_t, self, 0x15c) = ADDR(BaseRef_Vtable);

    CALL(ScreenObject_Destruct, self + 0x140);

    {
        uint32_t p = FIELD(uint32_t, self, 0x134);
        if (p != 0) {
            uint8_t c = *(uint8_t *)(p - 1);
            if (c == 0 || c == 0xff) {
                CALL(Mem_Free, p - 1);
            } else {
                *(uint8_t *)(p - 1) = (uint8_t)(c - 1);
            }
        }
    }

    FIELD(uint32_t, self, 0x134) = 0;
    FIELD(uint32_t, self, 0x138) = 0;
    FIELD(uint32_t, self, 0x13c) = 0;
    FIELD(uint32_t, self, 0xb4) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), self + 0xb4, 0x7fffffff);

    CALL(OwnVec_DeleteAll, self + 0x110);
    CALL(OwnVec_Clear, self + 0x110);
    CALL(AssetList_Destruct, self + 0xb4);

    {
        uint32_t p = FIELD(uint32_t, self, 0xa8);
        if (p != 0) {
            uint8_t c = *(uint8_t *)(p - 1);
            if (c == 0 || c == 0xff) {
                CALL(Mem_Free, p - 1);
            } else {
                *(uint8_t *)(p - 1) = (uint8_t)(c - 1);
            }
        }
    }

    FIELD(uint32_t, self, 0xa8) = 0;
    FIELD(uint32_t, self, 0xac) = 0;
    FIELD(uint32_t, self, 0xb0) = 0;
    FIELD(uint32_t, self, 0x28) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), self + 0x28, 0x7fffffff);

    {
        uint32_t last = FIELD(uint32_t, self, 0x8c);
        uint32_t first = FIELD(uint32_t, self, 0x88);
        CALL(OwnVec_Erase, self + 0x84, first, last);
    }
    CALL(OwnVec_Clear, self + 0x84);
    CALL(AssetList_Destruct, self + 0x28);

    return CALL(ScreenObject_Destruct, self);
}
