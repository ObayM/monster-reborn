#include "../pictures.h"

/* A message with one OK button: success or what is wrong with the deck. */
GAME_FN(0x473da0, THISCALL, uint8_t *, NoticeWindow_Construct,
        (uint8_t *self, uint32_t mouse, uint32_t kind, uint32_t x, uint32_t y))
{
    uint32_t combined[4];
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *combined_text = (uint8_t *)combined;
    uint32_t kind_string, prefix_string, page, picture_index, layout_object, picture;
    uint32_t vtable, method, entries, width, height, left;
    int32_t half;

    CALL(Panel_Construct, self);
    CALL(Array_ConstructEach, self + 0xf0, 0xc8u, 1u, AT_Button_Construct, AT_Button_Destruct);

    FIELD(uint32_t, self, 0x00) = ADDR(NoticeWindow_Vtable);
    FIELD(uint32_t, self, 0x9c) = mouse;
    FIELD(uint32_t, self, 0x1bc) = kind;

    kind_string = CALL(String_Construct, frame + 0x40,
                   (const char *)(uintptr_t)*(uint32_t *)(uintptr_t)(ADDR(NoticeWindow_Kinds) + (kind << 4)),
                   frame + 0x60);
    prefix_string = CALL(String_Construct, frame + 0x30, (const char *)STR(0x5eb5e0, "Mege/y/"), frame + 0x64);

    CALL(String_Concat, combined_text, prefix_string, kind_string);

    vtable = FIELD(uint32_t, self, 0x10);
    method = *(uint32_t *)(uintptr_t)vtable;
    CALL_THIS(method, self + 0x10,
              combined[0], combined[1],
              combined[2], combined[3]);

    CALL(String_Tidy, frame + 0x30, 1u);
    CALL(String_Tidy, frame + 0x40, 1u);

    page = FIELD(uint32_t, self, 0xbc);
    FIELD(uint32_t, self, 0x0c) = 0xbbbu;

    layout_object = FIELD(uint32_t, self, 0x60);
    FIELD(uint32_t, frame, 0x60) = page;
    vtable = *(uint32_t *)(uintptr_t)layout_object;
    method = *(uint32_t *)(uintptr_t)vtable;
    CALL_THIS(method, (void *)(uintptr_t)layout_object, frame + 0x60);

    picture_index = FIELD(uint32_t, frame, 0x60);
    vtable = FIELD(uint32_t, self, 0x10);
    method = *(uint32_t *)(uintptr_t)(vtable + 8u);
    CALL_THIS(method, self + 0x10, picture_index, 0xffffffffu);

    entries = FIELD(uint32_t, self, 0x38);
    *(uint32_t *)(uintptr_t)(entries + picture_index * 4u) = 0u;

    layout_object = FIELD(uint32_t, self, 0x70);
    picture = *(uint32_t *)(uintptr_t)(layout_object + picture_index * 8u + 4u);

    vtable = *(uint32_t *)(uintptr_t)picture;
    method = *(uint32_t *)(uintptr_t)(vtable + 0x38u);
    CALL_THIS(method, (void *)(uintptr_t)picture, frame + 0x10, frame + 0x14);

    width = FIELD(uint32_t, frame, 0x10);
    height = FIELD(uint32_t, frame, 0x14);

    half = (int32_t)width / 2;
    left = x - (uint32_t)half;
    half = (int32_t)height / 2;

    FIELD(uint32_t, self, 0xa0) = left;
    FIELD(uint32_t, self, 0xa4) = y - (uint32_t)half;

    CALL(NoticeWindow_ShowButtons, self);

    FIELD(uint32_t, self, 0xc0) = 0u;
    FIELD(uint32_t, self, 0xc4) = 1u;

    return self;
}
