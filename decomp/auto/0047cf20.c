#include "../decomp.h"

/* Destroys a large composite object, tearing down its members and owned buffers before invoking the base destructor. */
GAME_FN(0x47cf20, THISCALL, uint32_t, AlbumCardInfo_Destruct, (uint8_t *self))
{
    uint32_t p;

    CALL(String_Tidy, self + 0x34c, 1);

    FIELD(uint32_t, self, 0x2d0) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x2d0, 0x7fffffff);

    CALL(OwnVec_DeleteAll, self + 0x32c);
    CALL(OwnVec_Clear, self + 0x32c);
    CALL(AssetList_Destruct, self + 0x2d0);

    FIELD(uint32_t, self, 0x26c) = ADDR(Control_Vtable);
    FIELD(uint32_t, self, 0x270) = ADDR(SharedRef_MouseVtable);
    CALL(SharedRef_Unlink, self + 0x270);
    FIELD(uint32_t, self, 0x270) = ADDR(SharedRef_BaseVtable);

    p = FIELD(uint32_t, self, 0x260);
    if (p != 0) {
        uint8_t b = *(uint8_t *)(p - 1);
        if (b == 0 || b == 0xff) {
            CALL(Mem_Free, (void *)(p - 1));
        } else {
            *(uint8_t *)(p - 1) = (uint8_t)(b - 1);
        }
    }
    FIELD(uint32_t, self, 0x260) = 0;
    FIELD(uint32_t, self, 0x264) = 0;
    FIELD(uint32_t, self, 0x268) = 0;

    FIELD(uint32_t, self, 0x1e0) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), self + 0x1e0, 0x7fffffff);

    CALL(OwnVec_DeleteAll, self + 0x23c);
    CALL(OwnVec_Clear, self + 0x23c);
    CALL(AssetList_Destruct, self + 0x1e0);

    FIELD(uint32_t, self, 0x0) = ADDR(CardInfo_Vtable);

    FIELD(uint32_t, self, 0xdc) = 0x5da90c;
    CALL(Font_Destruct, self + 0x15c);
    CALL(Surface_Destruct, self + 0xdc);

    CALL(SharedRef_DestructTextLayout, self + 0xcc);
    FIELD(uint32_t, self, 0xc8) = ADDR(TextLayoutRef_BaseVtable);

    FIELD(uint32_t, self, 0xb8) = 0x5da904;
    CALL(SharedRef_Release, self + 0xb8);
    FIELD(uint32_t, self, 0xb8) = ADDR(SharedRef_BaseVtable);

    CALL(String_Tidy, self + 0xa8, 1);
    CALL(String_Tidy, self + 0x98, 1);
    CALL(ImageList_Destruct, self + 0x1c);
    CALL(CardArt_DestructBase, self + 0x18);

    return CALL(ScreenObject_Destruct, self);
}
