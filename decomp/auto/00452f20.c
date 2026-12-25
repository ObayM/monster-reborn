#include "../decomp.h"

/* Builds the chain-disable display: a Layout whose pictures come from "Mege/y/duel/chain/disable.txt". */
GAME_FN(0x452f20, THISCALL, uint32_t, DisableEffect_Construct, (uint8_t *self, uint8_t *source)) {
    uint8_t *layout;
    uint32_t layout_addr;
    uint32_t layout_alloc;
    uint8_t stack_alloc;
    uint32_t file_name[4];
    uint32_t folder_name[4];
    uint32_t full_name[4];
    uint32_t file_ref, folder_ref;
    uint32_t vtbl, load_fn;
    uint16_t card_word;
    int32_t i, count;

    CALL(ScreenObject_Construct, self, 1);

    FIELD(uint32_t, self, 0x10) = 0;
    layout = self + 0x18;
    layout_addr = (uint32_t)(uintptr_t)layout;

    card_word = *(const uint16_t *)source;
    FIELD(uint16_t, self, 0x14) = card_word;

    layout_alloc = layout_addr;
    CALL(AssetList_Construct, layout);

    FIELD(uint32_t, layout, 0x00) = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, layout + 0x5c);

    FIELD(uint32_t, layout, 0x00) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, layout, 0x6c) = 0;
    FIELD(uint32_t, layout, 0x78) = 0;
    FIELD(uint32_t, layout, 0x74) = 0;
    FIELD(uint32_t, layout, 0x70) = 0;

    FIELD(uint8_t, layout, 0x7c) = (uint8_t)layout_alloc;
    CALL(String_Tidy, layout + 0x7c, 0);

    FIELD(uint32_t, layout, 0x00) = ADDR(Layout_Vtable);
    FIELD(uint32_t, self, 0x00) = ADDR(DisableEffect_Vtable);

    file_ref = CALL(String_Construct, file_name, (const char *)STR(0x5ebdb0, "duel/chain/disable.txt"), &layout_alloc);

    /* Keep this read at this point: it observes a byte in the original stack frame. */
    stack_alloc = ORIG_STACK(uint8_t, 0x13);
    folder_ref = CALL(String_Construct, folder_name, (const char *)STR(0x5eb5e0, "Mege/y/"), &stack_alloc);

    CALL(String_Concat, full_name, folder_ref, file_ref);

    vtbl = FIELD(uint32_t, layout, 0x00);
    load_fn = *(uint32_t *)(uintptr_t)vtbl;
    CALL_THIS(load_fn, layout, full_name[0], full_name[1], full_name[2], full_name[3]);

    CALL(String_Tidy, folder_name, 1);
    CALL(String_Tidy, file_name, 1);

    vtbl = FIELD(uint32_t, layout, 0x00);
    count = (int32_t)CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 0x24), layout);
    if (count > 0) {
        i = 0;
        do {
            vtbl = FIELD(uint32_t, layout, 0x00);
            CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 0x08), layout, (uint32_t)i, 0xffffffffu);
            i++;
            vtbl = FIELD(uint32_t, layout, 0x00);
            count = (int32_t)CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 0x24), layout);
        } while (i < count);
    }

    FIELD(uint32_t, self, 0x0c) = 0x111;
    return layout_addr - 0x18;
}
