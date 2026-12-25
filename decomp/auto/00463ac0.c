#include "../decomp.h"

static void ReleaseStringRef_463ac0(uint8_t *p)
{
    if (p != 0) {
        uint8_t *hdr = p - 1;
        uint8_t c = *hdr;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, hdr);
        } else {
            *hdr = (uint8_t)(c - 1);
        }
    }
}

/* builds "Mege/y/" + path, passes it to a virtual method, then calls Label_SetPicture */
GAME_FN(0x463ac0, THISCALL, void, Label_LoadLayout,
        (uint32_t self, uint32_t path_alloc, uint8_t *path, uint32_t path_length, uint32_t path_room))
{
    uint32_t full_path[4] = { 0, 0, 0, 0 };
    uint8_t *base = (uint8_t *)guest_frame();
    const char *text;
    uint32_t pictures, path_copy, prefix, vtbl, fn;
    uint32_t full_alloc, full_text, full_length, full_room;
    uint32_t old_prefix_text, old_path_text;

    *(uint32_t *)(base + 0x14) = self;
    text = path ? (const char *)path : (const char *)ADDR(String_Empty);
    pictures = Label_Pictures;

    path_copy = CALL(String_Construct, base + 0x2c, text, base + 0x12);
    prefix = CALL(String_Construct, base + 0x1c, (const char *)STR(0x5eb5e0, "Mege/y/"), base + 0x13);

    *(uint32_t *)(base + 0x18) = (uint32_t)(base - 0x10);
    CALL(String_Concat, (uint8_t *)full_path, prefix, path_copy);

    full_alloc = full_path[0];
    full_text = full_path[1];
    full_length = full_path[2];
    full_room = full_path[3];

    vtbl = *(uint32_t *)pictures;
    fn = *(uint32_t *)vtbl;
    CALL_THIS(fn, pictures, full_alloc, full_text, full_length, full_room);

    old_prefix_text = *(uint32_t *)(base + 0x20);
    ReleaseStringRef_463ac0((uint8_t *)old_prefix_text);
    old_path_text = *(uint32_t *)(base + 0x30);
    *(uint32_t *)(base + 0x20) = 0;
    *(uint32_t *)(base + 0x24) = 0;
    *(uint32_t *)(base + 0x28) = 0;
    ReleaseStringRef_463ac0((uint8_t *)old_path_text);

    CALL(Label_SetPicture, *(uint32_t *)(base + 0x14), 0, 0);
    ReleaseStringRef_463ac0(path);
}
