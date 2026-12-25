#include "../types/asset_list.h"
#include "../types/surface.h"

/* A rectangle drawn with moving dashes. */
GAME_FN(0x4771a0, THISCALL, uint8_t *, DashRect_Construct, (uint8_t *self)) {
    uint32_t byval[4];
    uint8_t *const frame = (uint8_t *)guest_frame();
    uint8_t *pictures = self + 0x14;    /* the Layout describing the dash pictures */
    uint8_t *surface = self + 0xa0;

    /* the std::allocator bytes of the original frame, handed to the strings built here */
    FIELD(uint8_t, frame, 0x12) = ORIG_STACK(uint8_t, 0x12);
    FIELD(uint8_t, frame, 0x13) = ORIG_STACK(uint8_t, 0x13);
    FIELD(uint32_t, frame, 0x18) = (uint32_t)self;

    CALL(ScreenObject_Construct, self, 1);

    FIELD(uint32_t, frame, 0x14) = (uint32_t)pictures;
    CALL(AssetList_Construct, pictures);
    FIELD(uint32_t, pictures, 0x00) = ADDR(ImageList_BaseVtable);

    CALL(Vector_Construct, pictures + 0x5c);
    FIELD(uint32_t, pictures, 0x00) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, pictures, 0x6c) = 0;
    FIELD(uint32_t, pictures, 0x78) = 0;
    FIELD(uint32_t, pictures, 0x74) = 0;
    FIELD(uint32_t, pictures, 0x70) = 0;

    FIELD(uint8_t, pictures, 0x7c) = FIELD(uint8_t, frame, 0x12);
    CALL(String_Tidy, pictures + 0x7c, 0);

    FIELD(uint32_t, pictures, 0x00) = ADDR(Layout_Vtable);

    CALL(Surface_Construct, surface);

    FIELD(uint32_t, self, 0x130) = 0;
    FIELD(uint8_t, self, 0x148) = 1;
    FIELD(uint32_t, self, 0x00) = ADDR(DashRect_Vtable);
    FIELD(uint32_t, self, 0x10) = (uint32_t)self;

    uint32_t lineName = CALL(String_Construct, frame + 0x30, STR(0x5ec67c, "deck_c/line.txt"), frame + 0x12);
    FIELD(uint32_t, frame, 0x14) = lineName;

    uint32_t dirName = CALL(String_Construct, frame + 0x20, STR(0x5eb5e0, "Mege/y/"), frame + 0x13);
    FIELD(uint32_t, frame, 0x1c) = (uint32_t)byval;
    CALL(String_Concat, byval, dirName, FIELD(uint32_t, frame, 0x14));

    VCALL(pictures, ASSETLIST_LOAD_FROM_FILE, byval[0], byval[1], byval[2], byval[3]);

    CALL(String_Tidy, frame + 0x20, 1);
    CALL(String_Tidy, frame + 0x30, 1);

    VCALL(surface, SURFACE_CREATE_CLEARED, 3, 800, 0);

    FIELD(uint32_t, frame, 0x14) = 0;

    uint32_t refObject = FIELD(uint32_t, pictures, 0x50);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, refObject, 0), 0), (uint8_t *)refObject, (uint32_t)(frame + 0x14));

    uint32_t slot = FIELD(uint32_t, frame, 0x14);
    VCALL(pictures, ASSETLIST_USE, slot, 0xffffffff);

    slot = FIELD(uint32_t, frame, 0x14);
    uint32_t ages = FIELD(uint32_t, pictures, 0x28);
    FIELD(uint32_t, (uint8_t *)ages, slot * 4) = 0;

    slot = FIELD(uint32_t, frame, 0x14);
    uint32_t images = FIELD(uint32_t, pictures, 0x60);
    uint32_t sprite = FIELD(uint32_t, (uint8_t *)images, slot * 8 + 4);
    CALL(Sprite_DrawRotatedScaled, surface, sprite, 0, 0, 0x80, 0x10000, 0, 0, 0);

    FIELD(uint8_t, self, 0x04) = 0;
    return self;
}
