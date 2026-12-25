#include "../decomp.h"

/* destroys one of the two embedded sub-objects that share a global reference counter */
static void destroy_shared_sub_4769e0(uint8_t *p)
{
    FIELD(uint32_t, p, 0x00) = ADDR(Label_Vtable);
    {
        uint32_t c = Label_Users - 1;
        Label_Users = c;
        if (c == 0) {
            uint32_t obj = Label_Pictures;
            if (obj != 0) {
                uint32_t vtbl = FIELD(uint32_t, (uint8_t *)obj, 0x00);
                CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0x34), (uint8_t *)obj, 1);
                Label_Pictures = 0;
            }
        }
    }
    CALL(Surface_Destruct, p + 0x10);
    CALL(ScreenObject_Destruct, p);
}

/* destructor: tears down the two shared sub-objects, an embedded array, a refcounted string and a vector */
GAME_FN(0x4769e0, THISCALL, uint32_t, SideBalance_Destruct, (uint8_t *self))
{
    destroy_shared_sub_4769e0(self + 0x308);
    destroy_shared_sub_4769e0(self + 0x230);
    CALL(Array_DestructEach, self + 0xa8, 0x80, 3, AT_Surface_Destruct);
    {
        uint32_t p = FIELD(uint32_t, self, 0x90);
        if (p != 0) {
            uint8_t *q = (uint8_t *)(p - 1);
            uint8_t c = *q;
            if (c == 0 || c == 0xff) {
                CALL(Mem_Free, q);
            } else {
                *q = (uint8_t)(c - 1);
            }
        }
    }
    FIELD(uint32_t, self, 0x90) = 0;
    FIELD(uint32_t, self, 0x94) = 0;
    FIELD(uint32_t, self, 0x98) = 0;
    FIELD(uint32_t, self, 0x10) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x10, 0x7fffffff);
    {
        uint32_t a = FIELD(uint32_t, self, 0x70);
        uint32_t b = FIELD(uint32_t, self, 0x74);
        uint32_t r = CALL(Vector8_MoveObjects, b, b, a);
        CALL(OwnVec_DestroyRange, r, FIELD(uint32_t, self, 0x74));
        FIELD(uint32_t, self, 0x74) = r;
        {
            uint32_t p = FIELD(uint32_t, self, 0x70);
            while (p != r) {
                CALL(OwnedPtr_Delete, p, 0);
                p += 8;
            }
        }
        CALL(Mem_Free, FIELD(uint32_t, self, 0x70));
        FIELD(uint32_t, self, 0x70) = 0;
        FIELD(uint32_t, self, 0x74) = 0;
        FIELD(uint32_t, self, 0x78) = 0;
    }
    CALL(AssetList_Destruct, self + 0x10);
    return CALL(ScreenObject_Destruct, self);
}
