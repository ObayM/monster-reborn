#include "../types/chain_mark.h"

static uint32_t read32(uint32_t address)
{
    return *(uint32_t *)(uintptr_t)address;
}

static void write32(uint32_t address, uint32_t value)
{
    *(uint32_t *)(uintptr_t)address = value;
}

static int32_t mul32(int32_t a, int32_t b)
{
    return (int32_t)((uint32_t)a * (uint32_t)b);
}

/* draws one chain mark: a frame picture that fades in or out, with the chain number written over it */
GAME_FN(0x41f870, THISCALL, void, ChainMark_Draw, (ChainMark *mark, Surface *target)) {
    uint32_t frame = (uint32_t)(uintptr_t)guest_frame();
    int32_t time = mark->time;
    if (time == 0) return;

    if (time <= 0x80) {
        uint16_t spot = mark->spot.word;
        uint64_t pos = CALL64(Place_GetScreenPos, spot & 1, (spot >> 1) & 0x1f, (spot >> 6) & 0xff);
        int32_t x = (int32_t)(uint32_t)pos;
        int32_t y = (int32_t)(uint32_t)(pos >> 32);
        write32(frame + 0x28, (uint32_t)x);
        write32(frame + 0x2c, (uint32_t)y);

        int32_t step = time / 4;
        write32(frame + 0x20, (uint32_t)step);
        int32_t key = step;
        if (key > 0x19) key = 0x19;
        write32(frame + 0x10, (uint32_t)key);

        ImageList *pictures = (ImageList *)(uintptr_t)ChainMark_Pictures;
        void *mapper = pictures->ref.obj;
        VCALL(mapper, 0, frame + 0x10);
        uint32_t id = read32(frame + 0x10);
        VCALL(pictures, 0x08, id, 0xffffffff);
        FIELD(uint32_t *, pictures, 0x28)[id] = 0;
        OwnedPtr *images = (OwnedPtr *)pictures->images.first;
        Surface *frame_picture = (Surface *)images[id].ptr;

        VCALL(frame_picture, SURFACE_GET_SIZE, frame + 0x14, frame + 0x1c);
        int32_t frame_width = (int32_t)read32(frame + 0x14);
        int32_t frame_height = (int32_t)read32(frame + 0x1c);
        uint32_t target_vtbl = target->vtbl;
        write32(frame + 0x10, target_vtbl);
        int32_t frame_x = x - frame_width / 2;
        int32_t frame_y = y - frame_height / 2 - 0x10;
        CALL_THIS(read32(target_vtbl + SURFACE_COPY_KEYED), target, frame_picture,
                  (uint32_t)frame_x, (uint32_t)frame_y, 0, 0, 0);

        write32(frame + 0x10, 0);
        mapper = pictures->ref.obj;
        VCALL(mapper, 0, frame + 0x10);
        id = read32(frame + 0x10);
        VCALL(pictures, 0x08, id, 0xffffffff);
        FIELD(uint32_t *, pictures, 0x28)[id] = 0;
        images = (OwnedPtr *)pictures->images.first;
        Surface *digits_picture = (Surface *)images[id].ptr;
        write32(frame + 0x24, (uint32_t)(uintptr_t)digits_picture);

        VCALL(digits_picture, SURFACE_GET_SIZE, frame + 0x14, frame + 0x1c);

        int32_t number = mark->number;
        if (number != 0) {
            int32_t fade = (int32_t)read32(frame + 0x20) - 16;
            write32(frame + 0x20, (uint32_t)fade);

            int32_t rest = number;
            do {
                int32_t digit = rest % 10;
                int32_t width = (int32_t)read32(frame + 0x14);
                int32_t height = (int32_t)read32(frame + 0x1c);
                int32_t clamped_fade = fade < 0 ? 0 : fade;
                int32_t scale = 0x20 - clamped_fade;

                int32_t src_left = mul32(digit, width) / 10;
                int32_t src_right = mul32(digit + 1, width) / 10;
                int32_t digit_width = width / 10;
                int32_t dest_width = mul32(scale, digit_width) / 16;
                int32_t dest_height = mul32(scale, height) / 16;

                int32_t cur_x = (int32_t)read32(frame + 0x28);
                int32_t cur_y = (int32_t)read32(frame + 0x2c);
                int32_t draw_x = cur_x - dest_width / 2;
                int32_t draw_y = cur_y - dest_height / 2 + 0x16;
                uint32_t opacity = (uint32_t)clamped_fade << 4;

                uint32_t draw_vtbl = target->vtbl;
                write32(frame + 0x3c, 0);
                write32(frame + 0x38, (uint32_t)src_left);
                write32(frame + 0x44, (uint32_t)height);
                write32(frame + 0x40, (uint32_t)src_right);
                write32(frame + 0x34, (uint32_t)dest_height);
                write32(frame + 0x10, draw_vtbl);
                write32(frame + 0x30, (uint32_t)dest_width);

                CALL_THIS(read32(draw_vtbl + SURFACE_DRAW_FADED), target, digits_picture,
                          (uint32_t)draw_x, (uint32_t)draw_y, opacity,
                          frame + 0x38, frame + 0x30, 0);

                rest = rest / 10;
                int32_t next_width = (int32_t)read32(frame + 0x14);
                cur_x -= next_width / 10;
                write32(frame + 0x28, (uint32_t)cur_x);
            } while (rest != 0);
        }
        return;
    }

    uint16_t spot = mark->spot.word;
    uint64_t pos = CALL64(Place_GetScreenPos, spot & 1, (spot >> 1) & 0x1f, (spot >> 6) & 0xff);
    int32_t x = (int32_t)(uint32_t)pos;
    int32_t y = (int32_t)(uint32_t)(pos >> 32);
    write32(frame + 0x30, (uint32_t)x);
    write32(frame + 0x34, (uint32_t)y);

    int32_t step = (time - 0x80) / 4;
    write32(frame + 0x20, (uint32_t)step);
    int32_t key = 0x0f - step;
    if (key < 1) key = 1;
    write32(frame + 0x14, (uint32_t)key);

    ImageList *pictures = (ImageList *)(uintptr_t)ChainMark_Pictures;
    void *mapper = pictures->ref.obj;
    VCALL(mapper, 0, frame + 0x14);
    uint32_t id = read32(frame + 0x14);
    VCALL(pictures, 0x08, id, 0xffffffff);
    FIELD(uint32_t *, pictures, 0x28)[id] = 0;
    OwnedPtr *images = (OwnedPtr *)pictures->images.first;
    Surface *frame_picture = (Surface *)images[id].ptr;

    VCALL(frame_picture, SURFACE_GET_SIZE, frame + 0x10, frame + 0x1c);
    int32_t frame_width = (int32_t)read32(frame + 0x10);
    int32_t frame_height = (int32_t)read32(frame + 0x1c);
    uint32_t target_vtbl = target->vtbl;
    write32(frame + 0x24, target_vtbl);
    int32_t frame_x = x - frame_width / 2;
    int32_t frame_y = y - frame_height / 2 - 0x10;
    CALL_THIS(read32(target_vtbl + SURFACE_COPY_KEYED), target, frame_picture,
              (uint32_t)frame_x, (uint32_t)frame_y, 0, 0, 0);

    write32(frame + 0x14, 0);
    mapper = pictures->ref.obj;
    VCALL(mapper, 0, frame + 0x14);
    id = read32(frame + 0x14);
    VCALL(pictures, 0x08, id, 0xffffffff);
    FIELD(uint32_t *, pictures, 0x28)[id] = 0;
    images = (OwnedPtr *)pictures->images.first;
    Surface *digits_picture = (Surface *)images[id].ptr;
    write32(frame + 0x28, (uint32_t)(uintptr_t)digits_picture);

    VCALL(digits_picture, SURFACE_GET_SIZE, frame + 0x10, frame + 0x1c);

    int32_t number = mark->number;
    if (number != 0) {
        int32_t fade = 0x10 - (int32_t)read32(frame + 0x20);
        int32_t scale = 0x20 - fade;
        uint32_t opacity = (uint32_t)fade << 4;
        write32(frame + 0x24, (uint32_t)scale);
        write32(frame + 0x20, opacity);

        int32_t rest = number;
        do {
            int32_t digit = rest % 10;
            int32_t width = (int32_t)read32(frame + 0x10);
            int32_t height = (int32_t)read32(frame + 0x1c);
            int32_t cur_x = (int32_t)read32(frame + 0x30);

            int32_t src_left = mul32(digit, width) / 10;
            int32_t src_right = mul32(digit + 1, width) / 10;
            int32_t digit_width = width / 10;
            int32_t dest_width = mul32(digit_width, scale) / 16;
            int32_t dest_height = mul32(scale, height) / 16;

            int32_t cur_y = (int32_t)read32(frame + 0x34);
            int32_t draw_x = cur_x - dest_width / 2;
            int32_t draw_y = cur_y - dest_height / 2 + 0x16;

            uint32_t draw_vtbl = target->vtbl;
            write32(frame + 0x3c, 0);
            write32(frame + 0x38, (uint32_t)src_left);
            write32(frame + 0x44, (uint32_t)height);
            write32(frame + 0x40, (uint32_t)src_right);
            write32(frame + 0x18, (uint32_t)dest_height);
            write32(frame + 0x14, (uint32_t)dest_width);

            CALL_THIS(read32(draw_vtbl + SURFACE_DRAW_FADED), target, digits_picture,
                      (uint32_t)draw_x, (uint32_t)draw_y, opacity,
                      frame + 0x38, frame + 0x14, 0);

            rest = rest / 10;
            int32_t next_width = (int32_t)read32(frame + 0x10);
            cur_x -= next_width / 10;
            write32(frame + 0x30, (uint32_t)cur_x);
        } while (rest != 0);
    }
}
