#include "../decomp.h"

/* destroys one of the two embedded number labels and, when it was the last user, the pictures they share */
static void DestroySharedNumberLabel(uint8_t *label)
{
    FIELD(uint32_t, label, 0x00) = ADDR(Label_Vtable);
    uint32_t users = Label_Users - 1;
    Label_Users = users;
    if (users == 0) {
        uint32_t pictures = Label_Pictures;
        if (pictures != 0) {
            uint32_t vtbl = FIELD(uint32_t, (uint8_t *)pictures, 0x00);
            CALL_THIS(FIELD(uint32_t, (uint8_t *)vtbl, 0x34), (uint8_t *)pictures, 1);
            Label_Pictures = 0;
        }
    }
    CALL(Surface_Destruct, label + 0x10);
    CALL(ScreenObject_Destruct, label);
}

/* destructor: tears down the two shared labels, the panel surfaces, the layout's string and its picture vector */
GAME_FN(0x4769e0, THISCALL, uint32_t, SideBalance_Destruct, (uint8_t *self))
{
    DestroySharedNumberLabel(self + 0x308);
    DestroySharedNumberLabel(self + 0x230);
    CALL(Array_DestructEach, self + 0xa8, 0x80, 3, AT_Surface_Destruct);

    uint32_t text = FIELD(uint32_t, self, 0x90);
    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t refcount = *users;
        if (refcount == 0 || refcount == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(refcount - 1);
        }
    }
    FIELD(uint32_t, self, 0x90) = 0;
    FIELD(uint32_t, self, 0x94) = 0;
    FIELD(uint32_t, self, 0x98) = 0;

    FIELD(uint32_t, self, 0x10) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), self + 0x10, 0x7fffffff);

    uint32_t first = FIELD(uint32_t, self, 0x70);
    uint32_t last = FIELD(uint32_t, self, 0x74);
    uint32_t moved = CALL(Vector8_MoveObjects, last, last, first);
    CALL(OwnVec_DestroyRange, moved, FIELD(uint32_t, self, 0x74));
    FIELD(uint32_t, self, 0x74) = moved;
    for (uint32_t owned = FIELD(uint32_t, self, 0x70); owned != moved; owned += 8)
        CALL(OwnedPtr_Delete, owned, 0);
    CALL(Mem_Free, FIELD(uint32_t, self, 0x70));
    FIELD(uint32_t, self, 0x70) = 0;
    FIELD(uint32_t, self, 0x74) = 0;
    FIELD(uint32_t, self, 0x78) = 0;

    CALL(AssetList_Destruct, self + 0x10);
    return CALL(ScreenObject_Destruct, self);
}
